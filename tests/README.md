# Spine Runtimes Snapshot Testing

This test suite implements snapshot testing to ensure all Spine runtime implementations produce identical outputs to the Java reference implementation (spine-libgdx).

## Why Snapshot Testing?

When porting the Spine runtime to different languages, subtle bugs can be introduced - a constraint might be calculated incorrectly, the order of operations might have been ported incorrectly, or a default value might differ. Traditional unit tests can't catch all these discrepancies.

We use snapshot testing to solve this. Each runtime serializes its entire object graph to a standardized format, allowing byte-for-byte comparison between the reference implementation and ports. If outputs differ, we know exactly where the port diverged from the reference.

## The Challenge: Automatic Serializer Generation

To serialize the complete object graph, we need serializers that output every field and getter from every type in the runtime. Writing these by hand is:
- Tedious and error-prone
- Likely to miss fields or getters
- Difficult to maintain as the API evolves

We thus implement **automatic serializer generation** using API analysis and code generation.

## How It Works

### 1. API Analysis and core generation
We use [`lsp-cli`](https://github.com/badlogic/lsp-cli) to analyze the Java reference implementation:
```bash
./generate-serializers.sh
```

This process:
1. **Analyzes Java API** (`analyze-java-api.ts`): Uses Language Server Protocol to discover all types, fields, and getters in spine-libgdx (`tests/output/spine-libgdx-symbols.json`)
2. **Generates IR** (`generate-serializer-ir.ts`): Creates an enriched Intermediate Representation with all serialization metadata (`tests/output/analysis-result.json`)
3. **Generates Serializers**: Language-specific generators create serializers from the IR:
   - `generate-java-serializer.ts` → `spine-libgdx/spine-libgdx-tests/src/com/esotericsoftware/spine/utils/SkeletonSerializer.java`
   - `generate-cpp-serializer.ts` → `spine-cpp/tests/SkeletonSerializer.h`
   - `generate-haxe-serializer.ts` → `spine-haxe/spine-haxe/spine/utils/SkeletonSerializer.hx`
   - `generate-ts-serializer.ts` → `spine-ts/spine-core/tests/SkeletonSerializer.ts` (reads properties by reflection, mapping Java getters to TS fields, and reports members spine-ts doesn't have on stderr; `ts` comparisons relabel property IDs by first appearance instead of copying Java's)
   - C, C#, Dart and Swift TBD

The IR contains everything needed to generate identical serializers across languages:
- Type hierarchies and inheritance chains
- All properties (fields and getters) per type
- Enum value mappings
- Abstract type handling with instanceof chains
- Property categorization (primitive, object, array, enum)

### Serializer scope

The Java analysis starts from `SkeletonData`, `Skeleton`, and `AnimationState` and follows their public getters and public fields. It includes:
- The core `com.esotericsoftware.spine` data model and loaders.
- Attachments in `com.esotericsoftware.spine.attachments`.
- The serialized vector model: `ShapeAttachment`, `Style`, `Paint`, `Stroke`, `Fill`, and `Feather`.

It intentionally excludes renderer/framework packages (`render`, `gdx`, and `scene2d`), utility implementation classes, and vector compiler/binner/cache internals. Those objects are not part of a loaded skeleton's portable data model. `AnimationState.TrackEntry.getListener()` and `getMixInterpolation()` are also excluded because they expose callbacks or a libGDX strategy object rather than cross-runtime serializable state. Package scope is enforced in `src/analyze-java-api.ts`; individual API exceptions are documented in `java-exclusions.txt`.

### 2. Snapshot Testing

Each runtime has a `HeadlessTest` that:
1. **Loads** a skeleton file and atlas
2. **Creates** a SkeletonData structure and serializes it
3. **Constructs** a Skeleton and AnimationState from the SkeletonData
4. **Applies** an animation (if specified)
5. **Serializes** the resulting Skeleton and AnimationState

Run tests with:
```bash
# Test any runtime
./test.sh <language> <skeleton-path> <atlas-path> [animation-name]

# Compare Java vs C++ for spineboy's walk animation
./test.sh java ../examples/spineboy/export/spineboy-pro.skel ../examples/spineboy/export/spineboy-pma.atlas walk > java-output.json
./test.sh cpp ../examples/spineboy/export/spineboy-pro.skel ../examples/spineboy/export/spineboy-pma.atlas walk > cpp-output.json
diff java-output.json cpp-output.json
```

Languages: `java`, `cpp`, `c`, `ts`

### Load every Java export

Run:
```bash
./java-load-all.sh
```

The runner builds the Java headless-test jar, restores the tracked Eclipse metadata removed by Gradle, then loads every `examples/*/export/*.json` and `*.skel`, plus every `tests/fixtures/**/*.json` and `*.skel` (see `fixtures/README.md`) with the regionless `-` mode. It prefers a `-pma.atlas`; exports without an atlas use a regionless attachment loader. Every animation is stepped at 30 FPS through its full duration plus one step, both non-looping and looping. Paired JSON/binary `SkeletonData` differences are informational and grouped as hash format, float quantization, ordering/IDs, bone visibility, dark-color alpha, and IK bend direction. Only load or animation-application failures produce a nonzero exit code. Detailed results are written under `tests/output/java-load-all/`. Use `--no-build` to reuse the newest jar.

### Compare Java and C++ for every export

Run:
```bash
./compare-all.sh            # builds the Java jar, a C++ release build and a C++ sanitizer build, then compares
./compare-all.sh --no-build --filter spineboy --jobs 4
```

For every `examples/*/export/*.json` and `*.skel` (atlas chosen like `java-load-all`, `-` with a regionless attachment loader when there is none) and every `tests/fixtures/**/*.json` and `*.skel` (always `-`), both `HeadlessTest`s run in `--compare` mode, in two variants:

- `default`: the `SkeletonData` serialization, a setup pose `Skeleton`, and for every animation `Skeleton` + `AnimationState` snapshots at the start, middle and one step past the end (fresh skeleton, non-looping, 30 FPS, skeleton time advanced for physics), and after setting the next animation on track 0 (0.2s mix) and the one after on track 1 (alpha 0.5) and stepping 3 frames.
- `scaled`: loader scale 0.5 and skeleton scale (-1.5, 0.75); the setup pose, every skin and a copy of it made with the `Skeleton` copy constructor; every animation looping for 1.5 durations, a copy, then the next animation reversed with a 0.25s mix and the one after added on track 1 with a 0.1s delay and alpha 0.6.

Each snapshot also has a `DERIVED` section with values computed by methods that take parameters, which the serializer can't see: world vertices of every slot's applied attachment, the classification of every slot's and group's applied blend mode (`isSpecial`, `hasAmount`, `isSimple`), shape world bounds, scissor rectangles, point transforms, skeleton bounds with and without clipping, and for every region and mesh clipped in draw order the clipper's `visibility()`, `maxClippedVertices()` and the results of both `clipTriangles` overloads (positions only, and positions + UVs as renderers use).

In `--compare` mode both JSON writers write floats as their IEEE 754 bits (`Float.floatToIntBits`), so the comparison is bit for bit; the difference listing decodes them. Sections are streamed, hashed and compared; there is no float tolerance (the `-f` option of the single-file runner is not used). Files with differences are re-run to dump only the first differing sections to `tests/output/compare-all/<file>-<variant>/` and the differing JSON paths are printed. The C++ comparison uses a release build with `SPINE_STRICT_MATH` (`tests/output/cpp-build-release`). A debug ASan/UBSan build (`tests/output/cpp-build-sanitize`) then runs the same steps in `--apply-only` mode (no printing, but the `DERIVED` values are computed) for both variants, and a malformed-input pass (`--malformed`) that loads 48 truncations and 160 byte-flipped copies of every file from memory: each must fail with an error or load and survive being posed, animated and clipped, never crash (JSON gets 320 flips and 128 targeted escape mutations, eg `\u` with too few hex digits or a backslash at the end of the input). Every `tests/fixtures/malformed` file must fail to load with an error in C++ and through spine-c. A third sanitizer build without `SPINE_STRICT_MATH` runs the default variant with the default float math, and a sanitizer build of spine-c runs `spine-c/tests/smoke-test.c` for every file. Use `--no-sanitize` to skip the sanitizer runs.

A file that only one runtime loads fails the run. After a binary format change, exports written by an older editor can be listed in `STALE_EXPORTS` (`src/compare-all.ts`) until they are re-exported: they are reported as "stale export (Java cannot load)" and not compared, but C++ (and spine-c, under the sanitizers) must also fail to load them with an error, and a listed file both runtimes load is compared normally. The list is empty while all exports are current.

Outside `--compare` mode both JSON writers format floats like Java's `String.format("%.6f", value)` (the C++ writer emulates Java's half-up rounding of the shortest decimal representation). Both write `long` values (property IDs) exactly. Bit-identical results need spine-cpp's `SPINE_STRICT_MATH` CMake option: trigonometry and `pow` in double precision rounded to float like Java, and `-ffp-contract=off` so clang doesn't fuse multiply-adds (its default on e.g. arm64). The default build uses the faster float functions.

### Compare Java and TypeScript render commands

Run:
```bash
(cd ../spine-libgdx && ./gradlew :spine-libgdx-tests:fatJar)
npx tsx src/compare-render.ts [--scenes fullscreen,crowd,blend,spineboy] [--frames 0,7]
```

`RenderBench` (`spine-libgdx-tests` and `spine-ts/spine-core/tests/RenderBench.ts`) records the renderer benchmark scenes (see
below) into a `RenderCompiler` with fixed GPU capabilities, plans them for a 1280x720 view, and dumps every section's records,
state blocks, uniforms, the floats and indices the records reference (uploads, raster geometry, quads, group bounds), and the
resource table. Object table indices print as `o`. The script compares the dumps token by token with a relative float tolerance,
and checks that `spine-webgl/src/ShaderSources.ts` embeds the spine-libgdx shader files unchanged. Lines whose differing tokens
are the same integers in another order pass as "reordered": slab segment lists can order segments with nearly equal sort keys
differently, as JavaScript computes the keys in doubles.

### Renderer benchmark

`render-bench/index.html` renders four scenes with spine-webgl and reports CPU, frame, and GPU times (with
`EXT_disjoint_timer_query_webgl2`), and per frame the GL draws, render target binds, clears, and upload bytes:

- `fullscreen`: the `export-copy/shapes.json` fixture zoomed so its shapes cover the view: the vector shader's per pixel cost.
- `crowd`: 20 animated copies of the shapes fixture: CPU compile and upload cost.
- `blend`: 20 copies of `blend/blend-modes.json`: offscreen passes for groups, group clips, and special blend modes.
- `clips`: 20 copies of `render/group-clips.json`, the blend modes fixture with group clips on its combined groups (not run by
  default: `--scenes clips`).
- `spineboy`: 20 animated spineboys, raster only.

Run it in headless Chromium (SwiftShader without a GPU, so times only compare runs on the same machine):
```bash
npx tsx src/render-bench.ts --out output/render-bench/before --shots
npx tsx src/render-bench.ts --out output/render-bench/after --compare output/render-bench/before
```
`--runtime <path>` runs another spine-webgl IIFE build (relative to the repository root), eg one built from an earlier commit, to
diff a change's screenshots against the build before it. `--compare` diffs each scene's first frame against an earlier run's screenshots (`--tolerance`, default 2 per channel) and
writes `<scene>-diff.png` for scenes that differ. `--serve <port>` only serves the repository root, to open
`tests/render-bench/index.html` on another device; the page then sizes the canvas to the window at the device pixel ratio and
lists its results as JSON. `RenderBench bench <spine root>` (Java and TS) measures the compiler's CPU time for the same scenes.

## Debugging Port Failures

When outputs differ, you can pinpoint the exact issue:

2. **Value differences**: Different calculations or default values
3. **Animation differences**: Issues in constraint evaluation or animation mixing

Example: If a transform constraint is ported incorrectly, the skeleton state after animation will differ, showing exactly which bones have wrong transforms. This is a starting point for debugging.

## Output Format

The serializers produce consistent JSON with:
- All object properties in deterministic order
- Floats formatted to 6 decimal places
- Enums as strings
- Circular references marked as `"<circular>"`
- Type information for every object

Example output structure:
```
=== SKELETON DATA ===
{
  "type": "SkeletonData",
  "bones": [...],
  "slots": [...],
  ...
}
=== SKELETON STATE ===
{
  "type": "Skeleton",
  "bones": [...],
  "slots": [...],
  ...
}
=== ANIMATION STATE ===
{
  "type": "AnimationState",
  "tracks": [...],
  ...
}
```

## Project Structure

```
tests/
├── src/                          # TypeScript source files
│   ├── headless-test-runner.ts   # Main test runner
│   ├── analyze-java-api.ts       # Java API analyzer
│   ├── generate-serializer-ir.ts # IR generator
│   ├── generate-java-serializer.ts # Java serializer generator
│   ├── generate-cpp-serializer.ts  # C++ serializer generator
│   ├── generate-ts-serializer.ts   # TypeScript serializer generator
│   └── types.ts                  # Shared TypeScript types
├── test.sh                       # Main test script
├── generate-serializers.sh       # Regenerate all serializers
└── output/                       # Generated files (gitignored)
```

## HeadlessTest Locations

- **Java**: `spine-libgdx/spine-libgdx-tests/src/com/esotericsoftware/spine/HeadlessTest.java`
- **C++**: `spine-cpp/tests/HeadlessTest.cpp`
- **C**: `spine-c/tests/headless-test.c`
- **TypeScript**: `spine-ts/spine-core/tests/HeadlessTest.ts`