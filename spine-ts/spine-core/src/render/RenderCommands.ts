/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated November 14, 2026. Replaces all prior versions.
 *
 * Copyright (c) 2013-2026, Esoteric Software LLC
 *
 * You may integrate the Spine Runtimes into software or otherwise create
 * derivative works of the Spine Runtimes (collectively, "Products"), provided
 * that:
 *   (a) each user of the Products obtains their own Spine Editor license, unless
 *   you have licensed the Spine Editor and comply with Section 2 of the Spine
 *   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
 *   (b) Products made available to others do not substitute for the Spine Editor
 *   in creating or editing skeletons or animations for the Spine Runtimes; and
 *   (c) redistribution of the Products in any form includes this license and
 *   copyright notice.
 * A user is any person or entity that uses a Product other than to integrate
 * or evaluate the Spine Runtimes.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
 * SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

import { FloatArray, IntArray, ShortArray } from "../Arrays.js";
import { Utils } from "../Utils.js";
import type { Marker } from "./Marker.js";

/** Commands that a backend executes to render skeletons, independent of any graphics API. {@link RenderCompiler.emit} appends
 * commands, valid until {@link RenderCompiler.reset}. Records are a fixed size per opcode, field 0 is the opcode,
 * {@link size} steps a walk, fields a record doesn't use are 0. Each {@link sections | section} is one emitted plan:
 * producer passes, then the main pass split by {@link RUN_END}. Without {@link Groups.Buffered} groups a section is
 * only its main pass, in draw order.
 *
 * Rectangles are window space, bottom-left origin, in the pass target. A {@link DRAW}'s state block holds its full state except
 * what its flags declare host owned: main pass draws and paths inherit the host's stencil, scissor, and culling, producer passes
 * turn stencil off. Main pass draws under a scissor are scissored within the host's scissor. After a {@link RUN_END} executors
 * set all state again, not diffing against earlier draws and restoring the host's scissor. Backends without shaders read only the
 * blend, scissor, texture, and geometry of a DRAW.
 *
 * Colors are one light and dark pair per raster draw, quad, {@link FILL_PATH}, and {@link GROUP_BEGIN}, not per vertex:
 * `0xRRGGBBAA` for raster draws and paths, else floats ({@link COLOR_PAIR_SIZE}). Premultiplied when {@link pmaColors}.
 * Dark alpha is 0, or with {@link RenderConfig.linearColorSpace} how additive the draw is. Over a premultiplied source c (texture
 * sample, paint, or group) with premultiplied colors: `rgb = c.rgb * light.rgb + (c.a - c.rgb) * dark.rgb`, over a straight
 * source with straight colors: `rgb = c.rgb * light.rgb + (1 - c.rgb) * dark.rgb`, `a = c.a * light.a`. */
export class RenderCommands {
	/** Command opcodes. */
	static readonly UPLOAD = 0; static readonly PASS_BEGIN = 1; static readonly CLEAR = 2; static readonly DRAW = 3;
	static readonly PASS_END = 4; static readonly RUN_END = 5; static readonly GROUP_BEGIN = 6; static readonly GROUP_CLIP = 7;
	static readonly GROUP_END = 8; static readonly FILL_PATH = 9; static readonly CLIP_PATH_PUSH = 10;
	static readonly CLIP_PATH_POP = 11;

	/** Writes a CPU resource whole: {@link RenderResources.DATA} and {@link RenderResources.MESH} floats from an object array,
	 * {@link RenderResources.POLYGON_MESH} vec2 floats and uint16 indices. */
	static readonly UPLOAD_RESOURCE = 1; static readonly UPLOAD_OBJECT = 2; static readonly UPLOAD_OFFSET = 3;
	static readonly UPLOAD_COUNT = 4; static readonly UPLOAD_INDEX_OBJECT = 5; static readonly UPLOAD_INDEX_OFFSET = 6;
	static readonly UPLOAD_INDEX_COUNT = 7; static readonly UPLOAD_SIZE = 8;

	/** Target is a resource id or {@link TARGET_HOST}. Load is {@link LOAD} or {@link DONT_CARE}. A pass with LOAD may resume a
	 * target an earlier pass of the section left, keeping all of its content. Region x,y,w,h is the union of texels later passes
	 * sample. Clears may also write a guard texel outside it. A host pass's region is the plan's viewport, 0,0,0,0 when planned
	 * without one ({@link RenderCompiler.needsViewport} false, or {@link RenderCompiler.plan}): the host's viewport
	 * and scissor apply. */
	static readonly PASS_TARGET = 1; static readonly PASS_LOAD = 2; static readonly PASS_REGION = 3;
	static readonly PASS_BEGIN_SIZE = 7;

	static readonly TARGET_HOST = -1; static readonly LOAD = 0; static readonly DONT_CARE = 1;

	/** A scissored clear of x,y,w,h to a value in every channel, as float bits ({@link MathUtils.floatToRawIntBits}). */
	static readonly CLEAR_RECT = 1; static readonly CLEAR_VALUE = 5; static readonly CLEAR_SIZE = 6;

	/** DRAW fields: the {@link states} offset of its state, the texture binding, the geometry kind, the geometry, then the draw
	 * order: the index of the draw's first slot in its skeleton's applied draw order, -1 for draws of no slot. Raster draws share
	 * a state offset while the state is the same. Other draws may have their own state block even when equal. */
	static readonly DRAW_STATE = 1; static readonly DRAW_TEXTURE = 2; static readonly DRAW_GEOMETRY = 3;
	static readonly DRAW_ORDER = 14; static readonly DRAW_SIZE = 15;

	static readonly GEOMETRY_RASTER = 0; static readonly GEOMETRY_QUAD = 1; static readonly GEOMETRY_SLABS = 2;
	static readonly GEOMETRY_POLYGON = 3;

	/** RASTER geometry: object indices and offsets of x,y positions and u,v UVs (float offsets, of the first vertex's x or u) and
	 * of uint16 indices relative to the first vertex, then the index and vertex counts and the colors of every vertex. */
	static readonly RASTER_POSITIONS = 4; static readonly RASTER_POSITION_OFFSET = 5; static readonly RASTER_UVS = 6;
	static readonly RASTER_UV_OFFSET = 7; static readonly RASTER_INDICES = 8; static readonly RASTER_INDEX_OFFSET = 9;
	static readonly RASTER_INDEX_COUNT = 10; static readonly RASTER_VERTEX_COUNT = 11; static readonly RASTER_LIGHT = 12;
	static readonly RASTER_DARK = 13;

	/** QUAD geometry: the {@link values} offset of count quads of 4 world space x,y,u,v vertices (triangles 0,1,2 and 2,3,0), and
	 * the values offset of the color pair. */
	static readonly QUAD_VALUES = 4; static readonly QUAD_COUNT = 5; static readonly QUAD_COLOR = 6;

	/** A group color pair in {@link values}: light r, g, b, a, dark r, g, b, then the dark alpha, 0 unless a composite quad is
	 * partially additive with {@link RenderConfig.linearColorSpace}. */
	static readonly COLOR_PAIR_SIZE = 8;

	/** Mesh geometry: SLABS (mesh resource, first slab, slabs) and POLYGON (polygon mesh resource, first index, index count). */
	static readonly MESH_RESOURCE = 4; static readonly MESH_FIRST = 5; static readonly MESH_COUNT = 6;

	/** State fields. Viewport and scissor are x,y,w,h. Uniforms is the {@link values} offset of a {@link UNIFORMS_SIZE} block.
	 * Bindings are {@link NONE}, a resource id, or an object as `~index`, sampled as `u_data`, `u_paint`,
	 * `u_clip`, and `u_feather` (the DRAW texture as `u_texture`). */
	static readonly STATE_PROGRAM = 0; static readonly STATE_VARIANT = 1; static readonly STATE_BLEND = 2;
	static readonly STATE_FLAGS = 3; static readonly STATE_VIEWPORT = 4; static readonly STATE_SCISSOR = 8;
	static readonly STATE_UNIFORMS = 12; static readonly STATE_DATA = 13; static readonly STATE_PAINT = 14;
	static readonly STATE_CLIP = 15; static readonly STATE_FEATHER = 16; static readonly STATE_SIZE = 17;

	/** Binds the role's dummy: white texture, paint, and clip, zero feather. */
	static readonly NONE = -1;

	/** State flags. Main pass draws take the host viewport, their viewport rect being the one the uniforms were computed for (0
	 * when the plan needed none). Without CULL_OFF culling is the host's, in offscreen passes too. The scissor, the value under
	 * SCISSOR_MASK, is the host's, off, the scissor rect, or the scissor rect within the host's (main pass draws under a
	 * {@link ScissorAttachment}). */
	static readonly SCISSOR_HOST = 0; static readonly SCISSOR_OFF = 1; static readonly SCISSOR_RECT = 2;
	static readonly SCISSOR_HOST_RECT = 3; static readonly SCISSOR_MASK = 3; static readonly VIEWPORT_HOST = 4;
	static readonly CULL_OFF = 8; static readonly STENCIL_OFF = 16;

	/** Programs, built from the shader files beside this class. Defining `UBO` declares the uniforms as the std140 block
	 * `Uniforms`, else they are loose `u_*` uniforms. With {@link RenderConfig.linearColorSpace} define
	 * `LINEAR_COLOR` for every program but POLYGON.
	 * - RASTER: raster.vert + raster.frag, which includes raster.inc. Vertices are `a_position` (vec2), `a_light`
	 * and `a_dark` (rgba8, normalized), and `a_textureCoords` (vec2) for every raster.vert program. Its
	 * `ALPHA_254` is only for packed colors.
	 * - VECTOR: vector.vert + vector.frag. Define `BITOPS` for GLSL 1.30+ or ES 3.00, `SHADE` to call a
	 * `shade` the host appends. Vertices: {@link MESH_VERTEX_SIZE}.
	 * - POLYGON: polygon.vert + polygon.frag. Vertices are `a_position` (vec2).
	 * - COVERAGE: raster.vert + coverage.frag.
	 * - COMPOSITE: raster.vert + composite.frag, which includes raster.inc, and blend.inc with `BACKDROP`. `SHADE`
	 * (raster.vert with `WINDOW` and `SHADE`) calls a host `shade`, as for VECTOR.
	 * - COMPOSITE_SCREEN: raster.vert with `WINDOW` + composite.frag with `SCREEN`. `SHADE` as for COMPOSITE.
	 * Shading: with `SHADE`, VECTOR, COMPOSITE, and COMPOSITE_SCREEN call a host `shade`. Shade one of:
	 * - Lit members: every color pass, composites unshaded. For lighting that differs per draw (normal maps).
	 * - Lit composites: main pass only, composites included. Exact for lighting linear in color (light textures), except
	 * multiply, multiply2, screen, and exclusion inside combined groups, whose product terms are lit once, linear burn, whose
	 * alpha term is lit, and special blend modes, which blend unlit colors.
	 * Shading both lights combined groups twice. Never shade group clip or feather passes. */
	static readonly PROGRAM_RASTER = 0; static readonly PROGRAM_VECTOR = 1; static readonly PROGRAM_POLYGON = 2;
	static readonly PROGRAM_COVERAGE = 3; static readonly PROGRAM_COMPOSITE = 4; static readonly PROGRAM_COMPOSITE_SCREEN = 5;

	/** Variant bits, a superset of the features a draw uses. Raster, composite, and polygon bits are the shader define after the
	 * prefix. Raster `GROUP_CLIP` also needs `WINDOW` in raster.vert. vector.frag branches at runtime: its bits allow
	 * specialized programs. Composite bits apply to COMPOSITE and COMPOSITE_SCREEN, at most one per draw: `PREBLEND` for a
	 * combined group drawn with darken, lighten, linear burn, or multiply2, `BACKDROP` for a layer with a special blend
	 * mode, see {@link BLEND_BACKDROP}. */
	static readonly RASTER_GROUP_CLIP = 1; static readonly RASTER_PREBLEND = 2;

	static readonly COMPOSITE_PREBLEND = 1; static readonly COMPOSITE_BACKDROP = 2;

	static readonly VECTOR_FEATHER = 1; static readonly VECTOR_INNER_FEATHER = 2; static readonly VECTOR_GRADIENT = 4;
	static readonly VECTOR_TEXTURE_PAINT = 8; static readonly VECTOR_POLYGON_CLIP = 16; static readonly VECTOR_GROUP_CLIP = 32;
	static readonly VECTOR_COVERAGE = 64; static readonly VECTOR_LUMINANCE = 128;

	static readonly POLYGON_GROUP_CLIP = 1;

	/** {@link GROUP_CLIP} luminance weights, as CSS masking. */
	static readonly LUMINANCE_R = 0.2125; static readonly LUMINANCE_G = 0.7154; static readonly LUMINANCE_B = 0.0721;

	/** The least {@link GROUP_CLIP} remap softness, an 8-bit coverage step. */
	static readonly CLIP_SOFTNESS_MIN = 1 / 256;

	/** Blends numbered after the {@link BlendMode} ordinals, as GL factors (src color, dst color, src
	 * alpha, dst alpha) and color equation, alpha always adds. With shaders output is premultiplied. A shaderless backend with
	 * straight output uses the straight src color factor in parentheses:
	 * - normal: ONE (SRC_ALPHA), ONE_MINUS_SRC_ALPHA, ONE, ONE_MINUS_SRC_ALPHA, add.
	 * - additive: ONE (SRC_ALPHA), ONE, ZERO, ONE, add. Only with straight colors and for combined groups drawn fully additive,
	 * else it arrives as normal, how additive it is folded into the light alpha or, with {@link RenderConfig.linearColorSpace}, in
	 * the dark alpha.
	 * - multiply: DST_COLOR, ONE_MINUS_SRC_ALPHA, ZERO, ONE, add.
	 * - multiply2: DST_COLOR, SRC_COLOR, ZERO, ONE, add. The program outputs `rgb + (1 - a) / 2` (a straight pipeline
	 * `a * rgb + (1 - a) / 2`).
	 * - screen: ONE, ONE_MINUS_SRC_COLOR, ZERO, ONE, add.
	 * - darken: ONE, ONE, ZERO, ONE, min.
	 * - lighten: ONE, ONE, ZERO, ONE, max.
	 * - subtract: ONE (SRC_ALPHA), ONE, ZERO, ONE, reverse subtract (dst - src).
	 * - exclusion: ONE_MINUS_DST_COLOR, ONE_MINUS_SRC_COLOR, ZERO, ONE, add.
	 * - linear burn: ONE (SRC_ALPHA), ONE, ZERO, ONE, reverse subtract. The program outputs `a - rgb` (a straight pipeline
	 * `1 - rgb`).
	 * - COVERAGE and COMPOSITE: ONE, ONE_MINUS_SRC_ALPHA, ONE, ONE_MINUS_SRC_ALPHA, add.
	 * - COVERAGE_INVERSE: ZERO, ONE_MINUS_SRC_ALPHA, ZERO, ONE_MINUS_SRC_ALPHA, add.
	 * - MULTIPLY_DST: DST_COLOR, ZERO, DST_ALPHA, ZERO, add.
	 * - REPLACE: blending disabled.
	 * - BACKDROP: ONE, ONE_MINUS_SRC_ALPHA, ZERO, ONE, add.
	 * Modes outside {@link RenderConfig.blendModes} arrive as normal or their fallback. Hidden never arrives. The special blend
	 * modes (darkerColor to luminosity) have no fixed blend and arrive only as a {@link GROUP_BEGIN}'s blend, or as the preblend
	 * of a `BACKDROP` composite: a layer's buffer blended with the backdrop, the content its pass's target held under the
	 * layer, bound as `u_paint` at the buffer's texture coordinates. Its blend is BACKDROP, which keeps the target's alpha,
	 * or COMPOSITE for a layer that also draws where the backdrop is transparent. */
	static readonly BLEND_COVERAGE = 27; static readonly BLEND_COVERAGE_INVERSE = 28; static readonly BLEND_MULTIPLY_DST = 29;
	static readonly BLEND_COMPOSITE = 30; static readonly BLEND_REPLACE = 31; static readonly BLEND_BACKDROP = 32;

	/** Uniform block float offsets, the std140 layout of the programs' `Uniforms` block (`u_projection`, ...).
	 * Projection maps positions to clip space. Viewport is center x, y, half width, height: `window = ndc * zw + xy`. Clip
	 * map is `clip uv = window * xy + zw`, for COMPOSITE `texture uv * xy + zw`. For COVERAGE, and coverage only
	 * VECTOR draws when remapped (else zeros), it is the {@link GROUP_CLIP} remap's edge center, softness (0 for none), and
	 * background (the region's cleared value), then the mode (1 when inverse, plus 2 for luminance). Texture map is
	 * COMPOSITE_SCREEN's `texture uv = window * xy + zw`, VECTOR's x the data inverse height without `BITOPS`. Flags:
	 * x the texture representation (0 straight textures and output, 1 premultiplied, 2 straight premultiplied after sampling), y
	 * preblend (1 lighten, 2 darken, 3 linear burn, 4 multiply2, for a `BACKDROP` composite the special
	 * {@link BlendMode} ordinal, negative when the layer also draws where the backdrop is transparent),
	 * z vector coverage only (1 alpha, 2 luminance, 3 alpha minus luminance) or a `BACKDROP` composite's blend amount (0-1),
	 * w vector clip enabled. */
	static readonly UNIFORM_PROJECTION = 0; static readonly UNIFORM_VIEWPORT = 16; static readonly UNIFORM_CLIP_MAP = 20;
	static readonly UNIFORM_TEXTURE_MAP = 24; static readonly UNIFORM_FLAGS = 28; static readonly UNIFORMS_SIZE = 32;

	static readonly PASS_END_SIZE = 1;

	/** Ends a main pass draw run: the index in {@link markers}, or -1 after the final run. */
	static readonly RUN_MARKER = 1; static readonly RUN_END_SIZE = 2;

	/** {@link Groups.Nested}: begins drawing the group into a transparent offscreen, composited at its GROUP_END
	 * tinted by the color pair (a {@link values} offset) with a {@link BlendMode} ordinal. A special
	 * blend mode blends with the enclosing group's offscreen, never the host target. Amount is its blend amount (0-255, 255 for
	 * modes without one), applied as `spineBlendColor` in blend.inc does. Bounds is the {@link values} offset of the world
	 * minX, minY, maxX, maxY nothing in the group draws outside. */
	static readonly GROUP_BOUNDS = 1; static readonly GROUP_COLOR = 2; static readonly GROUP_BLEND = 3;
	static readonly GROUP_AMOUNT = 4; static readonly GROUP_BEGIN_SIZE = 5;

	/** Multiplies the open group by clip sources' coverage: the next count commands ({@link DRAW}s with {@link GEOMETRY_RASTER}
	 * in the source color with normal blending, or {@link FILL_PATH}s) drawn into a transparent mask offscreen. Coverage is the
	 * mask's alpha, or with luminance its premultiplied color's luminance ({@link LUMINANCE_R}), one minus that when inverse,
	 * then with remap (a {@link values} offset of the edge center and softness, else -1)
	 * `clamp((coverage - center) / softness + 0.5, 0, 1)`. A count of 0 is an empty mask. Follows the group's draws, before
	 * its GROUP_END, one per clip of a nested chain. */
	static readonly GROUP_CLIP_INVERSE = 1; static readonly GROUP_CLIP_COUNT = 2; static readonly GROUP_CLIP_LUMINANCE = 3;
	static readonly GROUP_CLIP_REMAP = 4; static readonly GROUP_CLIP_SIZE = 5;

	/** Composites the innermost open group. */
	static readonly GROUP_END_SIZE = 1;

	/** {@link Shapes.Paths}: fills a world space path ({@link values} offset, see {@link PATH_QUADRATICS}) nonzero
	 * with a paint ({@link values} offset, see {@link PAINT_SOLID}, -1 is solid white) tinted by the light and dark colors,
	 * blended by a {@link BlendMode} ordinal. Image is a {@link PAINT_IMAGE} paint multiplying the
	 * gradient paint, or -1. Texture is the {@link PAINT_IMAGE} paint's object as `~index`, else {@link NONE}. Feather is
	 * a {@link values} offset of strength, offset x, y (world), and inner (0 or 1), or -1. With `blur(p)` the path's
	 * coverage blurred by a sigma of {@link FEATHER_SIGMA} times the strength, and `p + offset` the path moved by the
	 * offset, an outer feather's coverage is `blur(p + offset)`, an inner feather's is `p * (1 - blur(p + offset))`,
	 * the shape in place. The paint moves by the offset in both. */
	static readonly FILL_PATH_PATH = 1; static readonly FILL_PATH_PAINT = 2; static readonly FILL_PATH_TEXTURE = 3;
	static readonly FILL_PATH_BLEND = 4; static readonly FILL_PATH_LIGHT = 5; static readonly FILL_PATH_DARK = 6;
	static readonly FILL_PATH_FEATHER = 7; static readonly FILL_PATH_IMAGE = 8; static readonly FILL_PATH_SIZE = 9;

	/** Path layout: contour count, then per contour its kind, point count n, and n x,y pairs. Quadratic contours have a start
	 * point then control, end pairs, line contours vertices. Every contour is closed. */
	static readonly PATH_QUADRATICS = 0; static readonly PATH_LINES = 1;

	/** Paint layout: kind, then solid r, g, b, a (straight), else a paint space to world 2x3
	 * (`world x = a x + b y + tx, y = c x + d y + ty`), then in paint space:
	 * - LINEAR: x1, y1, x2, y2, tile, stop count n, n stops of position, r, g, b, a (straight, all within 0 to 1, positions
	 * non-decreasing).
	 * - RADIAL: cx, cy, radius, tile, stops. FOCAL: cx, cy, radius, fx, fy, tile, stops: two-point conical from a zero radius
	 * circle at the focus, which is inside the circle.
	 * - CONIC: cx, cy, dx, dy, stops: t grows counterclockwise (y up) from the direction, 1 at a full turn.
	 * - IMAGE: a 2x3 from paint space to s, t (0 to 1 across the region), texture coordinates s0, t0 at s, t 0 and s1, t1 at 1
	 * (either may be the larger), tile s, tile t, then r, g, b, a multiplying the sample. Tiles repeat the region as its own
	 * image.
	 */
	static readonly PAINT_SOLID = 0; static readonly PAINT_LINEAR = 1; static readonly PAINT_RADIAL = 2;
	static readonly PAINT_FOCAL = 3; static readonly PAINT_CONIC = 4; static readonly PAINT_IMAGE = 5;
	/** Max stops for a gradient paint, normally 16 but possibly rewritten for reflect. */
	static readonly MAX_PAINT_STOPS = 16 * 2 + 2;

	/** Paint tile modes, {@link Tile} ordinals. */
	static readonly TILE_CLAMP = 0; static readonly TILE_REPEAT = 1; static readonly TILE_REFLECT = 2;
	static readonly TILE_NONE = 3;

	/** Gaussian blur sigma per feather strength. */
	static readonly FEATHER_SIGMA = 0.475;

	/** {@link PolygonClips.Path}: intersects the clip with a world space path's nonzero fill ({@link values}
	 * offset), or with its outside when inverse, until the CLIP_PATH_POP. Clip paths nest inside groups: pushed before draws and
	 * popped before every GROUP_*, RUN_END, and PASS_END. A {@link ScissorAttachment | scissor} is a rectangle path outside the
	 * polygon's. */
	static readonly CLIP_PATH_PATH = 1; static readonly CLIP_PATH_INVERSE = 2; static readonly CLIP_PATH_PUSH_SIZE = 3;

	static readonly CLIP_PATH_POP_SIZE = 1;

	/** Section fields: commands start, main pass start (its PASS_BEGIN), end, marker start and count, run count. */
	static readonly SECTION_COMMANDS = 0; static readonly SECTION_MAIN = 1; static readonly SECTION_END = 2;
	static readonly SECTION_MARKERS = 3; static readonly SECTION_MARKER_COUNT = 4; static readonly SECTION_RUNS = 5;
	static readonly SECTION_SIZE = 6;

	/** Indices in {@link objects} of the arenas: {@link values} and the CPU clipped geometry, refreshed at each emit. */
	static readonly OBJECT_VALUES = 0; static readonly OBJECT_CLIP_POSITIONS = 1; static readonly OBJECT_CLIP_UVS = 2;
	static readonly OBJECT_CLIP_INDICES = 3;

	/** {@link RenderResources.DATA} texels per row, as vector.frag addresses them. */
	static readonly DATA_WIDTH = 256;

	/** Floats per {@link RenderResources.MESH} vertex: `a_position` (vec2), `a_local` (vec2), `a_slab` (float),
	 * 4 per slab with the static indices 0,1,2,2,3,0 offset by 4 per slab. */
	static readonly MESH_VERTEX_SIZE = 5;

	commands: Int32Array = Utils.emptyi;
	commandsSize = 0;

	/** {@link STATE_SIZE} ints per DRAW state. */
	states: Int32Array = Utils.emptyi;
	statesSize = 0;

	/** Uniform blocks, quads, group bounds, paths, paints, and feathers. */
	values: Float32Array = Utils.emptyf;
	valuesSize = 0;

	/** CPU clipped output: positions and UVs as float pairs, triangles indexed from each draw's first vertex. */
	readonly clipPositions = new FloatArray(0);
	readonly clipUvs = new FloatArray(0);
	readonly clipIndices = new ShortArray(0);

	/** Arrays and host objects referenced by records: the arenas, then snapshot geometry, textures, attachment UV and index
	 * arrays, and upload arenas. */
	objects: unknown[] = [];
	objectsSize = 0;

	readonly sections = new IntArray(RenderCommands.SECTION_SIZE);

	/** The first {@link markerCount} are live, owned by their sections, readable after {@link RenderCompiler.reset} until the
	 * next sections reuse them. */
	readonly markers: Marker[] = [];
	markerCount = 0;

	/** True if the records' light and dark colors are premultiplied: {@link RenderConfig.pmaColors}. */
	pmaColors = false;

	/** Markers from {@link markerCount} up to this are stale but still hold references, until retired.
	 * @internal */
	markersUsed = 0;

	/** @internal */
	constructor () {
		const objects = this.objects;
		objects[RenderCommands.OBJECT_VALUES] = this.values;
		objects[RenderCommands.OBJECT_CLIP_POSITIONS] = this.clipPositions.items;
		objects[RenderCommands.OBJECT_CLIP_UVS] = this.clipUvs.items;
		objects[RenderCommands.OBJECT_CLIP_INDICES] = this.clipIndices.items;
		this.objectsSize = 4;
	}

	/** @internal */
	clear () {
		this.commandsSize = 0;
		this.statesSize = 0;
		this.valuesSize = 0;
		this.clipPositions.size = 0;
		this.clipUvs.size = 0;
		this.clipIndices.size = 0;
		this.objectsSize = 4;
		this.sections.clear();
		this.markerCount = 0;
	}

	/** @internal */
	retireMarkers (all: boolean) {
		const items = this.markers;
		const from = all ? 0 : this.markerCount;
		for (let i = from, n = this.markersUsed; i < n; i++)
			items[i].clear();
		this.markersUsed = from;
	}

	/** @internal */
	releaseObjects () {
		this.objects.fill(null, 4);
		this.objectsSize = 4;
	}

	static size (op: number): number {
		switch (op) {
			case RenderCommands.UPLOAD: return RenderCommands.UPLOAD_SIZE;
			case RenderCommands.PASS_BEGIN: return RenderCommands.PASS_BEGIN_SIZE;
			case RenderCommands.CLEAR: return RenderCommands.CLEAR_SIZE;
			case RenderCommands.DRAW: return RenderCommands.DRAW_SIZE;
			case RenderCommands.PASS_END: return RenderCommands.PASS_END_SIZE;
			case RenderCommands.RUN_END: return RenderCommands.RUN_END_SIZE;
			case RenderCommands.GROUP_BEGIN: return RenderCommands.GROUP_BEGIN_SIZE;
			case RenderCommands.GROUP_CLIP: return RenderCommands.GROUP_CLIP_SIZE;
			case RenderCommands.GROUP_END: return RenderCommands.GROUP_END_SIZE;
			case RenderCommands.FILL_PATH: return RenderCommands.FILL_PATH_SIZE;
			case RenderCommands.CLIP_PATH_PUSH: return RenderCommands.CLIP_PATH_PUSH_SIZE;
			case RenderCommands.CLIP_PATH_POP: return RenderCommands.CLIP_PATH_POP_SIZE;
			default: throw new Error(`Unknown opcode: ${op}`);
		}
	}

	/** Returns the index of an object binding, or -1 for a resource id or {@link NONE}. */
	static objectBinding (binding: number): number {
		return binding < RenderCommands.NONE ? ~binding : -1;
	}
}
