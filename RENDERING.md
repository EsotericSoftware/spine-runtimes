# Integrating the Spine skeleton renderer

This guide is for integrators writing a Spine Runtimes rendering backend for a game toolkit, engine, framework, or UI library. It covers the seam between the Spine Runtimes renderer and your rendering: what you call, what you receive, what you must execute, and the rules that keep the output correct.

Reference code:

- spine-libgdx `com.esotericsoftware.spine.render`: the compiler, its config, and the command and resource formats. Portable, no graphics API.
- spine-libgdx `com.esotericsoftware.spine.vector`: shape compilation and the shared `BinCache`.
- spine-libgdx `com.esotericsoftware.spine.gdx`: the libgdx backend (`SkeletonRenderer`, `GdxExecutor`, `SpineBatch`, `GLState`, `GdxCapabilities`, `GdxPrograms`, `GdxShaders`, `GdxBlend`). A complete GPU backend that uses only the public portable API.
- `spine-android/spine-android/src/main/java/com/esotericsoftware/spine/android/SkeletonRenderer.java`: a complete canvas backend.
- Shaders: `spine-libgdx/spine-libgdx/assets/com/esotericsoftware/spine/render/`, with translations in `spine-runtimes/shaders/`.

The javadocs are the schema: `RenderCommands` (records, programs, blends, uniforms), `RenderResources`, `RenderCompiler` (lifecycle), `RenderConfig`, `Capabilities`, and `Marker`. This guide explains how to use them and points to them rather than repeating them.

## 1. What you integrate

`RenderCompiler` makes all rendering decisions: draw order, tints, CPU clipping, shape geometry, offscreen targets, budgets, and resource sizes. It emits `RenderCommands`, which are flat arrays of fixed-size records plus an `objects` table of the arrays and textures those records reference. `RenderResources` lists the offscreen targets and buffers that commands refer to by id.

Your backend walks the records and owns the GPU or canvas objects. It does not decide what to draw, in what order, how big a page is, or when to free it.

### Per-frame lifecycle

```java
var compiler = new RenderCompiler(RenderConfig.gpu(capabilities), 0); // 0: resource id range

// Every frame:
compiler.beginFrame(frameId, millis);     // host frame counter, wall clock
compiler.begin();
for (Skeleton skeleton : visibleSkeletons)
   compiler.record(skeleton, null, null); // freeze the pose
int count = compiler.unitCount();
for (int next = 0; next < count;) {
   next = compiler.plan(next, count, projection, viewportX, viewportY, viewportWidth, viewportHeight);
   int section = compiler.emit();
   backend.execute(compiler.getCommands(), compiler.getResources(), section);
}
compiler.reset();                         // after the backend is done with the product
```

Each `record` call adds a unit to the recording: a skeleton, or a shape recorded without one (section 2). Plans cover ranges of units. The rules are in the `RenderCompiler` javadoc. Most often missed:

- Every `plan` must be emitted before the next `plan`.
- `begin` throws while sections exist.
- `reset` releases the product (the sections) but keeps the recording, so the recording can be planned again.
- After an exception in `plan` or `emit`, call `reset` before rendering again.

The libgdx `SkeletonRenderer` wraps this lifecycle in a batch-like API: `record`, an optional `prepare`, then `draw` until it returns null. It's a good model for the public API of your own backend.

### Choosing a config

Start from a `RenderConfig` preset. `validate()` checks for invalid combinations.

| Preset | Your backend draws | Needs | Loses |
|---|---|---|---|
| `raster()` | Textured triangles with your own pipeline | Nothing | Shapes and group clip, combined groups render uncombined |
| `canvas()` | Triangles, layers, filled paths, clip paths (Skia, Android, Flutter, CoreGraphics, Canvas2D) | Nothing | Blend modes the canvas lacks, feathers if `pathFeathers` is `OMIT` |
| `gpu(capabilities)` | Everything, through producer passes and the runtime's programs | `Capabilities` | Whatever the capabilities lack (see the `gpu` javadoc) |

A GPU backend that can't render offscreen yet can start with `raster()` and move to `gpu()` later without changing how it calls the compiler.

Notes:

- **Colors.** `pmaTextures` describes your textures, all of a recording's: mixed atlases are unsupported, so check atlas pages' `pma` where you load them. With `shaders` set, colors are premultiplied and the programs output premultiplied color. Without shaders, `pmaColors` is your shader's color representation (canvases take straight colors). Premultiplied colors need no blend change for additive: it arrives as normal, folded into the light alpha. `RenderCommands.pmaColors` reports the representation.
- **Vertex limit.** Set `maxRasterVertices` to your batch or mesh limit for uint16 indices.
- **Tint black.** One-color backends set `tintBlack` false.
- **Blend modes.** Clear the `blendModes` bits for modes you can't draw. Those modes then draw as normal, or for a special blend mode with the slot's or group's fallback. Special blend modes need group buffers (`BUFFERED` groups with `Capabilities.combinedGroups` and 3 fragment samplers, or `NESTED` groups), else they use their fallback too.

`Capabilities` is plain data: device facts you supply, from which it derives features. Probing the device is backend code. `GdxCapabilities.get()` is an example, it verifies render target formats by building a framebuffer. Pass `maxFragmentSamplers` as the device's texture units minus those you reserve for your own shaders. You may report lower limits than the device has, for example to avoid a driver bug.

Unsupported content and content over budget are omitted whole. `getOmitted()` is a sticky flag that reports either case, even without metrics. Surface it to your users so silently missing content is not an integration complaint.

## 2. Recording, planning and views

Recording freezes poses into a snapshot. It is independent of the camera and makes no graphics calls. Planning compiles a range of recorded units for one view: a world-to-clip projection and a viewport in window pixels.

Plans depend on the view because antialiasing, offscreen buffer sizes, culling, and scissor rects are measured in pixels. **Record once, then plan and emit once per view**: each camera, each split-screen viewport, XR eye, etc.

Static and rigidly moving shapes reuse cached work, as do further views at a similar scale.

When `needsViewport()` is false, you may pass zeros for the viewport, and the section's only view-dependent data is the projection (`u_projection`) and `Marker.transform`. A backend that takes the main-pass projection from its own camera can then reuse the section for all views. Configs whose output never depends on the view can use `plan(from, to)`, see `RenderConfig.viewDependent()`.

Projective views work: the projection maps the skeleton's XY plane. Compose the projection as camera view-projection times the skeleton object's model matrix (see section 3, Coordinates).

### Budgets and plan splits

Budgets apply per product, meaning the sections between resets, and per compiler. If you run several compilers, split your frame budget across them.

`plan` stops before the first unit that doesn't fit in the remaining budget, and returns that unit's index. Loop as shown in section 1. A unit too large on its own has its excess content dropped, and `getOmitted()` reports it. If you emit every section before executing any, for example to run all producers first, the budget covers them all together.

Record skeletons that draw together into one recording and plan them together. One plan shares uploads and pages and merges vector draws across skeletons, while separate plans per skeleton cost more. Use `record`'s `transform` for per-skeleton parent transforms, and `endRun` (section 3) where host content goes between skeletons or shapes.

### Shapes without skeletons

`record(shape, transform, color)` records a `ShapeAttachment` alone, for vector drawing without a skeleton, as if its slot had color `color` and its bone had world transform `transform`. The transform doesn't scale world space strokes and feathers. Style blend modes apply. Scissors, groups, and clips are ignored. A weighted shape throws.

The transform and color are copied, the shape itself is read until `reset` (section 10). Call `ShapeAttachment.modified()` before recording after a geometry edit. A shape recorded several times draws with each record's transform and color. Each shape is its own unit, so budgets can end a plan between shapes.

### Render threads

Recording, planning, and emitting make no graphics calls. Two patterns work:

- **Record on the game thread, plan on the render thread.** `record` copies the pose state that planning reads, so the game thread may pose the skeleton again right away. Attachment data, though, is read live until `reset` (section 10). Hand the compiler to the render thread, which plans, emits, executes, and calls `reset`. To overlap frames, alternate two compilers that have distinct `compilerIndex` values.
- **Do everything on the game thread and copy at hand-off.** Record, plan, and emit, then copy what the GPU work reads (upload arenas, raster arrays, quads, uniform blocks, command records), then `reset`.

## 3. Walking the command stream

Walk with `i += RenderCommands.size(commands[i])`. `RenderCommands.sections` gives each section's command range, main-pass start, markers, and run count.

A `BUFFERED` section contains uploads, then producer passes, then the main pass into the host target, split into runs. Draw-order configs emit only a main pass.

Sections in a product are not self-contained: later sections may read what earlier ones uploaded. **Execute a product's uploads and producer passes in emission order.** Main passes may run after all producers. On tile-based GPUs, run every producer before the frame's main render pass begins. Otherwise each producer splits the main pass and the GPU stores and reloads the partly drawn frame. libgdx's `SkeletonRenderer.prepare` does this.

**The main pass never switches render targets.** Anything that needs a target is a producer pass. Retained engines and separators rely on this, so don't break it in your executor.

### Passes and clears

`PASS_BEGIN` has a load action. `LOAD` keeps the target's contents. `DONT_CARE` means the prior contents aren't needed: the pass's own `CLEAR`s define every texel sampled from it. There is never a whole-target clear.

`CLEAR` is a scissored clear of a rect to any value, a float stored as its bits (`Float.intBitsToFloat`), and it may write one guard texel beyond the region. Where your API can't clear a rect (some APIs clear only a whole attachment at load), draw a quad instead. Clearing more than the rect corrupts pages that sections share.

An offscreen target may have several passes, with other targets' passes between them, and later passes sample what earlier ones wrote. Store every pass's result. A `LOAD` pass leaves every texel it doesn't draw or clear as it was, outside its region too. A `DONT_CARE` pass may leave the rest of the attachment undefined.

A `COLOR` target may hold many groups, each drawn scissored to its region: honor a state's scissor in producer passes too.

The host target is never sampled. Its pass is always `LOAD`: it draws over what the host drew.

A multisampled target resolves at least the pass region, which holds every texel later passes sample. Resolving the whole attachment is fine when the multisample attachment is stored at each pass's end and loaded by `LOAD` passes. On GL the resolve is `glBlitFramebuffer`, which honors the scissor test: disable it first.

### DRAW

A DRAW points to a state block (`STATE_*`) and carries a texture binding and geometry. Sampler bindings take one of three forms:

- `NONE`: bind the role's dummy. The texture, paint, and clip dummies are white. The feather dummy is zero.
- A resource id.
- `~index` into `objects` (decode with `RenderCommands.objectBinding`).

Raster draws with identical state can optionally share an offset, as can composites. A batch of either can continue while both the state offset **and** the texture binding are unchanged.

Dispatch on the geometry kind (`GEOMETRY_*`): raster triangles (section 6), `QUAD_COUNT` quads for composites, a slab range of a `MESH` resource, or an index range of a `POLYGON_MESH` resource. Backends without shaders read only a draw's blend, scissor, texture, and geometry.

### Runs and markers

Separators passed to `record` split runs: each separator slot starts a run, and `endRun` ends a run after what was recorded so far. Every `endRun` ends a run, so consecutive calls give an empty run and a call before any `record` an empty first run: a loop over mixed content needs no special cases. Each run ends with a `RUN_END` carrying a `Marker` index, or -1 after the final run. Draw host content between runs, such as particles between slots.

A marker describes the state at the separator, so host content can match it. Multiply your content by `tint`. Never sample a group clip page outside `groupClipBounds`, because pages are shared. Markers are metadata only, nothing is applied to host content automatically. In libgdx, `SkeletonRenderer.getGroupClipTexture(marker)` resolves the page.

**After `RUN_END`, set the full state again.** Don't diff against earlier draws, and restore the host scissor. In the other direction, host content must restore whatever state your executor tracks. The `SkeletonRenderer.draw` javadoc lists libgdx's.

### Coordinates

- Rects (regions, clears, viewports, scissors) are window space with a bottom-left origin, in the pass's target.
- **Projection.** Every DRAW maps positions with its state's `u_projection`. Main pass draws carry the plan's projection, which a backend may take from its own camera. Producer pass draws may carry another, so use the state's there.
- The programs compute window positions from the clip-space position and `u_viewport`, not `gl_FragCoord`, so keep `u_viewport` consistent with the viewport and projection you actually apply.
- **Offset viewports.** Producer pass viewports may extend outside their target. If your API rejects that (Metal validation, for example), clamp the viewport. Then apply the matching clip-space scale and offset after `u_projection`, **and set `u_viewport` to the clamped viewport**, so window positions, and every clip, feather, and `shade` lookup derived from them, stay unchanged.
- **Target rows.** Target texel row r (texture t = (r + 0.5) / height) holds GL window row r. Texture coordinates in records, uniforms, and data pages rely on it, so flipping t when binding can't work. Passes on targets keep the plan's rects. With the shipped shaders:
  - GL, GLES, WebGL, and Vulkan (SPIR-V compiled from the GLSL): clip y -1 already lands on row 0.
  - Metal and D3D: the MSL and HLSL translations keep GL clip y, which puts +1 on row 0. In passes on targets negate clip y: negate the second row of `u_projection` and `u_viewport.w` for every draw, which leaves window positions unchanged.
  - WebGPU: the WGSL translations already negate clip y in the vertex entry point, after `v_position`.
- **Host target.** The main pass follows the host target's orientation. Where its row 0 is the top (Vulkan, Metal, D3D, and WebGPU swapchains), convert its rects to `targetHeight - y - h` and draw clip y +1 at the top:
  - Metal and D3D: the MSL and HLSL translations do so as is.
  - Vulkan: use a negative-height viewport, with y `targetHeight - y` and height `-h`. Scissors convert as rects.
  - WebGPU: apply the Metal and D3D negation above, which cancels the WGSL's.
- **Winding.** Storing GL rows where framebuffer row 0 is the top mirrors the image, reversing winding. On Vulkan, Metal, D3D, and WebGPU swap the front face in every pass on a target, never in a host pass drawn with clip y +1 at the top.
- **Projection convention.** Configs that emit window rects or pages (`BUFFERED` groups, GPU shapes, and window scissors) need the GL-convention projection. Never pass one that your engine has already flipped for the graphics API: that inverts winding, window rects, and page mappings. For `canvas()` the projection only sets pixel tolerances and culling, so spine-android's y-down ortho is fine there.

### Scissor, culling, stencil

The state flags declare what the host owns. The `SCISSOR_*`, `VIEWPORT_HOST`, `CULL_OFF`, and `STENCIL_OFF` javadoc gives each one's meaning.

- Main-pass draws take the host viewport. Make the host viewport match the one you passed to `plan`.
- Main-pass draws under a scissor attachment intersect their rect with the host's scissor.
- Without `CULL_OFF`, culling is the host's, in offscreen passes too.
- Main-pass draws inherit the host's stencil, so UI masks apply. If your offscreen targets have stencil attachments, or your pipeline objects carry stencil state, honor `STENCIL_OFF` explicitly.

## 4. Resources

Keep one backend object per resource id:

- Ids are stable across sections and resets, and unique across compilers. Give every compiler that feeds your backend a distinct `compilerIndex`.
- Recreate the object when the id's generation changes.
- Dispose objects whose id is `RELEASED` at your next scan (`GdxExecutor.scan`).
- Create lazily, sized from the table. Formats and filtering are in the `RenderResources` kind and flag javadoc.

**Uploads.** `UPLOAD` writes a CPU-written resource whole.

- Size `DATA` storage from the table's rows, not from an upload's count. If your storage has more rows than the table, the vector program's `u_textureMap.x` must address your rows.
- Within a product, later uploads are supersets of earlier ones. A backend that runs all uploads first can keep only the last upload per resource (`GdxExecutor.prepare`).

**Frames in flight.** Never sub-update storage the GPU may still read: respecify, orphan, or use a ring slot per frame in flight. Tile-based GPUs copy-on-write buffers updated in place. A ring per frame suffices only with one product per frame. Resetting after each plan writes a resource several times per frame, which needs storage per upload.

**Targets.** Targets clamp to edge. `COLOR` targets hold premultiplied color, `COVERAGE` targets hold coverage in red. `LINEAR` targets need linear filtering, whatever their kind. Others are sampled 1:1, so any filter works. Flags are fixed for a generation. A product samples only targets it produced, in the sampling section or an earlier one, so objects may be created lazily in producer passes.

On GL a target attached for drawing must not be bound to a unit any sampler of the current program references. No pass samples its own target, so binding every sampler a program declares, dummies included, before its first draw in each pass is enough, and targets may stay bound afterward. A backend caching bindings across passes must reset the cache at each pass.

**Context loss.** Each product regenerates all GPU content it samples. Recreate objects between products (after context loss, or after `releaseResources()`), never within a product.

**Sizing and retention are the compiler's job.** It decides sizes, growth, pooling, and eviction. Mirror the table, and don't free objects the table still lists.

## 5. Programs and shaders

Copy the shader files verbatim. The `PROGRAM_*` javadoc maps each program and variant bit to files and defines. When compiling:

- **Includes.** Replace each `#include` with that file: `raster.inc`, `linear.inc`, and `blend.inc` (`GdxShaders.includes`).
- **Derivatives.** The coverage program enables `GL_OES_standard_derivatives` on ES 1.00 when the device has it, else its clip remap has no antialiasing width.
- **Versions.** Every file compiles as GLSL 1.10 or ES 1.00 without a `#version` line. libgdx falls back to 1.50 for desktop core profiles (`GdxShaders.program`).
- **`BITOPS`.** Define `BITOPS` for the vector program on GLSL 1.30+ or ES 3.00. Without it, the vector program runs as an arithmetic variant for ES 1.00 and WebGL1 (`GdxPrograms.vector`).
- **Quality defines.** `vector.frag`'s `VECTOR_*` quality defines default to the `RenderSettings` defaults. If you change `RenderSettings`, prepend matching defines, as `GdxPrograms` does.
- **Linear color space.** For a target that blends in linear space, set `RenderConfig.linearColorSpace` and define `LINEAR_COLOR` for the raster, group clipped raster, composite, coverage, and vector programs. Textures must be straight and sampled with sRGB decoding. Host raster shaders call `linear.inc`'s `spineLinearPma` on the vertex colors, then scale the light alpha by one minus the dark alpha, as `raster.vert` does.

### Translations

`spine-runtimes/shaders/` holds HLSL, MSL, and WGSL translations, plus a GLSL copy of the sources. See its README for naming and variants. Read binding numbers from each file or by reflection, they differ between programs. The vector translations are the `BITOPS` variant. `SHADE` variants aren't translated, so translate your own with your `shade` appended.

### Uniforms and bindings

Every program uses one std140 uniform block (`UNIFORM_*`, `UNIFORMS_SIZE`). Each state block points to its values. Without `UBO` defined, the members are loose uniforms.

The texture representation (`u_flags.x`) is per state, not per config or material: a draw sampling a target carries 1, as targets are premultiplied, whatever `pmaTextures`.

Set `u_clipMap` (`UNIFORM_CLIP_MAP` javadoc) for every `COVERAGE` draw and every coverage only vector draw (`u_flags.z` nonzero), not only for clipped draws.

Bind a valid dummy for every sampler a program declares. Vulkan and WebGPU require valid descriptors, and the programs sample dummies instead of branching.

### Blends

The `BLEND_*` javadoc gives each blend's factors and equations. `BlendMode.hidden` doesn't draw. Use separate color and alpha equations, as every mode except normal preserves destination alpha.

Programs output premultiplied color, so a transparent host target holds premultiplied color: composite it with ONE, ONE_MINUS_SRC_ALPHA. With premultiplied colors, only a combined group drawn fully additive carries the additive blend, on its composite.

**Preblend.** Some modes require the output adjusted by `u_flags.y` before blending:

| Mode | `u_flags.y` | Blend | Premultiplied output | Straight output |
|---|---|---|---|---|
| lighten | 1 | max | unchanged | `a * rgb` |
| darken | 2 | min | `rgb + 1 - a` | `a * rgb + 1 - a` |
| linear burn | 3 | reverse subtract, ONE, ONE | `a - rgb` | `1 - rgb` |
| multiply2 | 4 | DST_COLOR, SRC_COLOR | `rgb + (1 - a) / 2` | `a * rgb + (1 - a) / 2` |

- A host shader replacing `RASTER` must call `spinePreblend`, as `raster.frag` does (with `LINEAR_COLOR`, multiply2 converts to sRGB first). Otherwise draw these with the runtime's raster program instead, as libgdx does (`SpineBatch` javadoc).
- A pipeline without the runtime's programs outputs the table's values itself, or clears the mode's bit from `blendModes`.

**Special blend modes.** Modes from `darkerColor` to `luminosity` (`BlendMode.isSpecial`) arrive as composites with the `BACKDROP` variant, which samples a copy of the destination from `u_paint`. `abs(u_flags.y)` is the mode's `BlendMode` ordinal, so a backend may compile a program per mode instead of branching on the uniform.

**Engines with preset blend modes only.**

- Premultiplied multiply is `dst * (src + 1 - a)`, so a modulate preset is exact when the shader outputs `rgb + 1 - a` with alpha 1.
- `COVERAGE` and `COMPOSITE` are premultiplied alpha blending, `COVERAGE_INVERSE` is modulate by `1 - alpha`, `MULTIPLY_DST` is modulate, and `BACKDROP` is premultiplied alpha blending that keeps destination alpha.
- Without separate alpha equations, min and max also apply to alpha.
- Linear burn needs a reverse subtract preset with ONE, ONE. Multiply2 needs a "multiply 2x" preset (DST_COLOR, SRC_COLOR). Both need the outputs in the preblend table.

## 6. Raster draws

A `RASTER` geometry references its arrays in place (`RASTER_*`):

- Positions and UVs as separate float arrays.
- uint16 indices, relative to the draw's first vertex.
- One light and dark color pair for the whole draw. Read the colors per channel, never by host byte order. Dark alpha is 0 unless `linearColorSpace` is set (section 5).

Tints are already applied to the color pair, as is additive with premultiplied colors. The tint black formula is in the `RenderCommands` class javadoc. Hosts without vertex colors can tint per draw.

Positions are world space, including the `record` transform. Shaderless backends apply their own camera transform.

**Vertex limits.** Oversized and CPU-clipped draws are already split to `maxRasterVertices`.

**Reference identity.** Positions change every recording. UVs and indices of unclipped draws are the attachment's own arrays, or the current sequence frame's. A retained backend can compare references and offsets, and re-upload UVs and indices only when they change. CPU-clipped geometry lives in the `clip*` arenas, which each emit refreshes, so treat it as new each time.

**Textures.** A raster draw's texture binding is the object your atlas loader attached to the region. Composites bind resource ids instead.

**Group clips.** Group-clipped raster draws sample a clip page. Your own raster materials must do the same (section 7), or clipped groups need an explicit unsupported policy.

## 7. Host shaders and lighting

The runtime's programs are unlit. Lighting is yours, added through hooks.

**Raster.** Host shaders replacing `RASTER` call `raster.inc`'s functions in its stated order: `spineTint`, then your lighting, then the group clip coverage multiply, then `spinePreblend`. Output must be premultiplied. `raster.frag` is the reference.

**Vector and composites.** With `SHADE` defined, `vector.frag` and `composite.frag` call a `shade(color, world, target)` that you append after the file. It receives premultiplied color after coverage and clips. In a producer pass, `target` is offset from window pixels by the plan's viewport origin minus the draw's viewport origin. Screen-space light lookups add that offset. Shapes have no normals. libgdx: `SkeletonRenderer.setVectorShade`.

**Which passes to shade.** Choose lit members or lit composites, as the `PROGRAM_*` javadoc describes. Never shade group clip or feather passes.

## 8. Canvas toolkits

`canvas()` emits one draw-order main pass per section, with straight colors and textures. spine-android's `renderToCanvas` is a complete walk:

| Command | Android Canvas |
|---|---|
| `DRAW` | Batched `drawVertices`, the page's `BitmapShader` local matrix scales UVs to pixels |
| `GROUP_BEGIN` | `saveLayer(bounds, paint)` with alpha, a color filter for the tint, and the blend |
| `GROUP_CLIP` | `saveLayer(bounds, DST_IN` or `DST_OUT)`, draw the next `count` commands, `restore`. Luminance or remap: `DST_IN` with a coverage color matrix, luminance layers filled opaque black first |
| `GROUP_END` | `restore` |
| `FILL_PATH` | `Path` with a paint: solid, gradient, bitmap, or gradient times bitmap shader (`ComposeShader`, multiply) |
| `CLIP_PATH_PUSH`, `CLIP_PATH_POP` | `save` + `clipPath` (`clipOutPath` when inverse), `restore` |

- **Group bounds.** `GROUP_BOUNDS` is already padded for antialiasing and blur. Use it as the layer bounds.
- **Clip masks.** A group clip needs its own mask layer: drawing with DST_IN leaves pixels outside the source untouched. Color filters see straight colors, so a luminance mask draws its sources over opaque black: the layer's color is then the premultiplied color. The coverage and the remap's edge center and softness fit one color matrix row for alpha (spine-android `coverageFilter`).
- **Skipping layers.** Skip layers that composite to nothing (spine-android `groupMode`).
- **Hosts with limited layers.** If your layers take only alpha and a blend (CoreGraphics), or there are no layers (Canvas2D), tint in an extra offscreen step.
- **Paths.** Strokes, dashes, and trims arrive as fills, so you fill only closed nonzero paths. Paint layouts are in the `PAINT_*` javadoc. Use the paint's 2x3 matrix as the shader's local matrix. A `FILL_PATH_IMAGE` paint multiplies the gradient paint. Each paint has its own 2x3, and the tint applies to the product, not to each paint. Paths are world space: draw them on a canvas whose matrix is your world-to-view transform.
- **Tile modes.** `TILE_CLAMP`, `TILE_REPEAT`, and `TILE_REFLECT` map to the canvas's clamp, repeat, and mirror. `TILE_NONE` is a decal mode: transparent outside the gradient's 0 to 1 or the image. Without one, emulate it. Extend a linear gradient past its ends with transparent hard stops at t 0 and 1, and a radial or focal one past its radius with a transparent hard stop at 1 only (their t is never below 0). Extend rather than clamp at the ends: a clamped t lands on the inner side of a hard stop at an end (Skia), so the transparent color never shows. Clamp an image whose region has a transparent texel border. spine-android does so before API 31. Under `TILE_NONE`, degenerate paints (coincident linear points, a zero radius, an image 2x3 of zeros) draw nothing.
- **Feathers.** A feather is a Gaussian blur with sigma `FEATHER_SIGMA` × strength × view scale. Canvas output is close to GPU output, not identical. See the `FILL_PATH` javadoc and spine-android's `feather`.
- **Blends.** Map to the canvas's modes, and composite group layers with `GROUP_BLEND`. Multiply, screen, and exclusion match over an opaque backdrop. Subtract, linear burn, and multiply2 have no canvas equivalent, so mask them out of `blendModes` (spine-android masks more on old API levels). Canvas blends write alpha, which differs only on transparent targets.
- **Special blend modes.** They arrive only as a `GROUP_BLEND`. Composite the layer with the canvas's mode. Canvas modes have no blend amount: apply `GROUP_AMOUNT` to the layer's color as `blend.inc`'s `spineBlendColor` does, or draw the full mode. Canvases with W3C modes mask the others out of `blendModes` (darker color, lighter color, vivid light, linear light, pin light, hard mix, divide).
- **Clip edges.** Canvas clip paths antialias, while Spine's polygon clips are hard edged.

## 9. Retained engines

Engines that draw later from meshes and materials can consume the stream as data: every draw carries its full state, passes are explicit, and nothing depends on ambient state.

- **Producers.** Every section's producer passes, in emission order, go into a per-camera command buffer that runs before the camera's main pass. Keep producers there, they carry their own cull and stencil flags. A target may have several passes, with other targets' passes between them: keep their order, and load rather than clear when a pass begins with `LOAD`.
- **Runs.** Each run of the main pass becomes an ordered part, such as a renderer or a mesh with submeshes. Separators then become sort points between slots.
- **Submeshes.** Merge adjacent draws with the same state offset and texture binding. Preserve repeated order such as `A, B, A`, don't collect draws by material. Where engine batching could fold non-adjacent repeats, give each submesh a distinct dummy property.
- **Geometry.** Copy raster arrays with the color pair per vertex, and quads with their draw's color pair per vertex. Draw `SLABS` from the `MESH` resource, or copy them out of its upload. The vector vertex (`MESH_VERTEX_SIZE`) needs full float32 channels: `a_slab` must be exact up to `DATA_WIDTH` × `maxDataPageRows()`, so no half or normalized formats.
- **Index limits.** Split before uint16 or an engine mesh limit into the next ordered part.
- **Materials.** Use one material per (program, variant bits, blend). Values shared by every renderer under a camera, such as `u_viewport` and shared pages, can be per-camera globals.
- **Per-camera lifetimes.** If several cameras' products can be in flight together, back each resource id with one object per camera, and per frame in flight for CPU-written kinds. Assign each camera's meshes, materials, textures, bounds, and producer buffer in one step, and keep them alive until that camera's draws finish.
- **Bounds.** For culling, use `Skeleton.getBounds`, which includes padded shape bounds, transformed by the `record` transform. Alternatively, call `ShapeAttachment.getWorldBounds` with the transform per shape.
- **One plane per skeleton.** Per-slot depth offsets can't be exact once groups or shapes flatten into a producer texture. Keep slot order without z offsets, or reject the combination.
- **Per-slot data.** Draws carry `DRAW_ORDER`, the index in its skeleton's applied draw order of the draw's first slot, for depth offsets or per-slot materials (-1 for draws of no slot, such as shapes recorded without a skeleton). A raster draw is one slot. A vector draw may batch consecutive slots and a composite draws a combined group, so their later slots share the first one's depth. Where depth tested content must go between two shapes, a separator slot there ends the vector draw.

## 10. Threading

The contract is in the `RenderCompiler` and `BinCache` javadocs. For hand-off patterns, see section 2.

- **One thread per compiler at a time.** Use one compiler per worker thread, not per task: a stolen task uses the thief's compiler. Another thread reads a compiler's product only after that compiler is done with it.
- **Frame ids.** Call `beginFrame` at least once per frame before planning, always with the host's frame counter shared by all compilers, never a per-recording count. Repeating the same id is allowed, libgdx calls it at every recording.
- **Shared bin cache.** Construct the compilers with one `BinCache` so shapes the compilers share are compiled once. On the owner thread, while no compiler plans, call `merge()` once per frame, after the frame's last plan (all views) and before any next `beginFrame`, even in frames without plans. Work cached in frame N is available to every compiler from frame N+1.
- **Metrics.** Sum per-compiler `Metrics` with `Metrics.add`.

What must not change:

- **During `record`:** that skeleton's pose.
- **From `record` until `reset`:** the attachment data that planning and the product read: styles, paints, shape vertices, UV and index arrays, and textures. Also skeleton data and skins (lookups are safe across threads, edits are not). Call `ShapeAttachment.modified()` before recording, after any shape geometry edit.
- **Group bounds** are fixed at recording, so edits that grow a shape need a new recording.

## 11. Checklist

- [ ] `plan` in a loop until it returns the end of the range.
- [ ] `reset` only after the backend is done with the product.
- [ ] Clears are scissored to their rect.
- [ ] Rects are bottom-left, target rows hold GL rows, and only the host target's rects are converted.
- [ ] Window positions come from `v_position` and `u_viewport`.
- [ ] Mirror the resource table and size `DATA` from its rows.
- [ ] Bind dummies for `NONE`.
- [ ] Use separate color and alpha blend equations.
- [ ] Each compiler has a distinct `compilerIndex`.

Common mistakes:

- Planning once and drawing for each camera, when `needsViewport()` is true.
- Drawing producer passes with the host camera instead of the state's `u_projection`.
- Folding an offset viewport into the projection without updating `u_viewport`.
- Batching draws by state offset while ignoring the texture binding.
- Ringing CPU-written storage per frame while resetting per plan.
- Collecting draws by material.
- One plan per skeleton for vector crowds.
- Host raster shaders that light after the clip multiply, or that output straight color.
- Shading feather or clip passes, or shading both members and composites.
