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

package com.esotericsoftware.spine.render;

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.util.Arrays;

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.ShortArray;

import com.esotericsoftware.spine.attachments.ScissorAttachment;

/** Commands that a backend executes to render skeletons, independent of any graphics API. {@link RenderCompiler#emit()} appends
 * commands, valid until {@link RenderCompiler#reset()}. Records are a fixed size per opcode, field 0 is the opcode,
 * {@link #size(int)} steps a walk, fields a record doesn't use are 0. Each {@link #sections section} is one emitted plan:
 * producer passes, then the main pass split by {@link #RUN_END}. Without {@link RenderConfig.Groups#BUFFERED} groups a section is
 * only its main pass, in draw order.
 * <p>
 * Rectangles are window space, bottom-left origin, in the pass target. A {@link #DRAW}'s state block holds its full state except
 * what its flags declare host owned: main pass draws and paths inherit the host's stencil, scissor, and culling, producer passes
 * turn stencil off. Main pass draws under a scissor are scissored within the host's scissor. After a {@link #RUN_END} executors
 * set all state again, not diffing against earlier draws and restoring the host's scissor. Backends without shaders read only the
 * blend, scissor, texture, and geometry of a DRAW.
 * <p>
 * Colors are one light and dark pair per raster draw, quad, {@link #FILL_PATH}, and {@link #GROUP_BEGIN}, not per vertex:
 * {@code 0xRRGGBBAA} for raster draws and paths, else floats ({@link #COLOR_PAIR_SIZE}). Premultiplied when {@link #pmaColors}.
 * Dark alpha is 0, or with {@link RenderConfig#linearColorSpace} how additive the draw is. Over a premultiplied source c (texture
 * sample, paint, or group) with premultiplied colors: {@code rgb = c.rgb * light.rgb + (c.a - c.rgb) * dark.rgb}, over a straight
 * source with straight colors: {@code rgb = c.rgb * light.rgb + (1 - c.rgb) * dark.rgb}, {@code a = c.a * light.a}. */
public class RenderCommands {
	/** Command opcodes. */
	static public final int UPLOAD = 0, PASS_BEGIN = 1, CLEAR = 2, DRAW = 3, PASS_END = 4, RUN_END = 5, GROUP_BEGIN = 6,
		GROUP_CLIP = 7, GROUP_END = 8, FILL_PATH = 9, CLIP_PATH_PUSH = 10, CLIP_PATH_POP = 11;

	/** Writes a CPU resource whole: {@link RenderResources#DATA} and {@link RenderResources#MESH} floats from an object array,
	 * {@link RenderResources#POLYGON_MESH} vec2 floats and uint16 indices. */
	static public final int UPLOAD_RESOURCE = 1, UPLOAD_OBJECT = 2, UPLOAD_OFFSET = 3, UPLOAD_COUNT = 4, UPLOAD_INDEX_OBJECT = 5,
		UPLOAD_INDEX_OFFSET = 6, UPLOAD_INDEX_COUNT = 7, UPLOAD_SIZE = 8;

	/** Target is a resource id or {@link #TARGET_HOST}. Load is {@link #LOAD} or {@link #DONT_CARE}. A pass with LOAD may resume a
	 * target an earlier pass of the section left, keeping all of its content. Region x,y,w,h is the union of texels later passes
	 * sample. Clears may also write a guard texel outside it. A host pass's region is the plan's viewport, 0,0,0,0 when planned
	 * without one ({@link RenderCompiler#needsViewport()} false, or {@link RenderCompiler#plan(int, int)}): the host's viewport
	 * and scissor apply. */
	static public final int PASS_TARGET = 1, PASS_LOAD = 2, PASS_REGION = 3, PASS_BEGIN_SIZE = 7;
	static public final int TARGET_HOST = -1, LOAD = 0, DONT_CARE = 1;

	/** A scissored clear of x,y,w,h to a value in every channel, as float bits ({@link Float#floatToRawIntBits(float)}). */
	static public final int CLEAR_RECT = 1, CLEAR_VALUE = 5, CLEAR_SIZE = 6;

	/** DRAW fields: the {@link #states} offset of its state, the texture binding, the geometry kind, the geometry, then the draw
	 * order: the index of the draw's first slot in its skeleton's applied draw order, -1 for draws of no slot. Raster draws, and
	 * in affine views the composites of unclipped groups, share a state offset while the state is the same. Consecutive draws with
	 * one state offset and texture can be drawn as one. Other draws may have their own state block even when equal. */
	static public final int DRAW_STATE = 1, DRAW_TEXTURE = 2, DRAW_GEOMETRY = 3, DRAW_ORDER = 14, DRAW_SIZE = 15;
	static public final int GEOMETRY_RASTER = 0, GEOMETRY_QUAD = 1, GEOMETRY_SLABS = 2, GEOMETRY_POLYGON = 3;
	/** RASTER geometry: object indices and offsets of x,y positions and u,v UVs (float offsets, of the first vertex's x or u) and
	 * of uint16 indices relative to the first vertex, then the index and vertex counts and the colors of every vertex. */
	static public final int RASTER_POSITIONS = 4, RASTER_POSITION_OFFSET = 5, RASTER_UVS = 6, RASTER_UV_OFFSET = 7,
		RASTER_INDICES = 8, RASTER_INDEX_OFFSET = 9, RASTER_INDEX_COUNT = 10, RASTER_VERTEX_COUNT = 11, RASTER_LIGHT = 12,
		RASTER_DARK = 13;
	/** QUAD geometry: the {@link #values} offset of count quads of 4 world space x,y,u,v vertices (triangles 0,1,2 and 2,3,0), and
	 * the values offset of the color pair. */
	static public final int QUAD_VALUES = 4, QUAD_COUNT = 5, QUAD_COLOR = 6;
	/** A group color pair in {@link #values}: light r, g, b, a, dark r, g, b, then the dark alpha, 0 unless a composite quad is
	 * partially additive with {@link RenderConfig#linearColorSpace}. */
	static public final int COLOR_PAIR_SIZE = 8;
	/** Mesh geometry: SLABS (mesh resource, first slab, slabs) and POLYGON (polygon mesh resource, first index, index count). */
	static public final int MESH_RESOURCE = 4, MESH_FIRST = 5, MESH_COUNT = 6;

	/** State fields. Viewport and scissor are x,y,w,h. Uniforms is the {@link #values} offset of a {@link #UNIFORMS_SIZE} block.
	 * Bindings are {@link #NONE}, a resource id, or an object as {@code ~index}, sampled as {@code u_data}, {@code u_paint},
	 * {@code u_clip}, and {@code u_feather} (the DRAW texture as {@code u_texture}). */
	static public final int STATE_PROGRAM = 0, STATE_VARIANT = 1, STATE_BLEND = 2, STATE_FLAGS = 3, STATE_VIEWPORT = 4,
		STATE_SCISSOR = 8, STATE_UNIFORMS = 12, STATE_DATA = 13, STATE_PAINT = 14, STATE_CLIP = 15, STATE_FEATHER = 16,
		STATE_SIZE = 17;
	/** Binds the role's dummy: white texture, paint, and clip, zero feather. */
	static public final int NONE = -1;
	/** State flags. Main pass draws take the host viewport, their viewport rect being the one the uniforms were computed for (0
	 * when the plan needed none). Without CULL_OFF culling is the host's, in offscreen passes too. The scissor, the value under
	 * SCISSOR_MASK, is the host's, off, the scissor rect, or the scissor rect within the host's (main pass draws under a
	 * {@link ScissorAttachment}). */
	static public final int SCISSOR_HOST = 0, SCISSOR_OFF = 1, SCISSOR_RECT = 2, SCISSOR_HOST_RECT = 3, SCISSOR_MASK = 3,
		VIEWPORT_HOST = 4, CULL_OFF = 8, STENCIL_OFF = 16;

	/** Programs, built from the shader files beside this class. Defining {@code UBO} declares the uniforms as the std140 block
	 * {@code Uniforms}, else they are loose {@code u_*} uniforms. With {@link RenderConfig#linearColorSpace} define
	 * {@code LINEAR_COLOR} for every program but POLYGON.
	 * <ul>
	 * <li>RASTER: raster.vert + raster.frag, which includes raster.inc. Vertices are {@code a_position} (vec2), {@code a_light}
	 * and {@code a_dark} (rgba8, normalized), and {@code a_textureCoords} (vec2) for every raster.vert program. Its
	 * {@code ALPHA_254} is only for libGDX's packed colors.
	 * <li>VECTOR: vector.vert + vector.frag. Define {@code BITOPS} for GLSL 1.30+ or ES 3.00, {@code SHADE} to call a
	 * {@code shade} the host appends. Vertices: {@link #MESH_VERTEX_SIZE}.
	 * <li>POLYGON: polygon.vert + polygon.frag. Vertices are {@code a_position} (vec2).
	 * <li>COVERAGE: raster.vert + coverage.frag.
	 * <li>COMPOSITE: raster.vert + composite.frag, which includes raster.inc, and blend.inc with {@code BACKDROP}. {@code SHADE}
	 * (raster.vert with {@code WINDOW} and {@code SHADE}) calls a host {@code shade}, as for VECTOR.
	 * <li>COMPOSITE_SCREEN: raster.vert with {@code WINDOW} + composite.frag with {@code SCREEN}. {@code SHADE} as for COMPOSITE.
	 * </ul>
	 * Shading: with {@code SHADE}, VECTOR, COMPOSITE, and COMPOSITE_SCREEN call a host {@code shade}. Shade one of:
	 * <ul>
	 * <li>Lit members: every color pass, composites unshaded. For lighting that differs per draw (normal maps).
	 * <li>Lit composites: main pass only, composites included. Exact for lighting linear in color (light textures), except
	 * multiply, multiply2, screen, and exclusion inside combined groups, whose product terms are lit once, linear burn, whose
	 * alpha term is lit, and special blend modes, which blend unlit colors.
	 * </ul>
	 * Shading both lights combined groups twice. Never shade group clip or feather passes. */
	static public final int PROGRAM_RASTER = 0, PROGRAM_VECTOR = 1, PROGRAM_POLYGON = 2, PROGRAM_COVERAGE = 3,
		PROGRAM_COMPOSITE = 4, PROGRAM_COMPOSITE_SCREEN = 5;

	/** Variant bits, a superset of the features a draw uses. Raster, composite, and polygon bits are the shader define after the
	 * prefix. Raster {@code GROUP_CLIP} also needs {@code WINDOW} in raster.vert. vector.frag branches at runtime: its bits allow
	 * specialized programs. Composite bits apply to COMPOSITE and COMPOSITE_SCREEN, at most one per draw: {@code PREBLEND} for a
	 * combined group drawn with darken, lighten, linear burn, or multiply2, {@code BACKDROP} for a layer with a special blend
	 * mode, see {@link #BLEND_BACKDROP}. */
	static public final int RASTER_GROUP_CLIP = 1, RASTER_PREBLEND = 2;
	static public final int COMPOSITE_PREBLEND = 1, COMPOSITE_BACKDROP = 2;
	static public final int VECTOR_FEATHER = 1, VECTOR_INNER_FEATHER = 2, VECTOR_GRADIENT = 4, VECTOR_TEXTURE_PAINT = 8,
		VECTOR_POLYGON_CLIP = 16, VECTOR_GROUP_CLIP = 32, VECTOR_COVERAGE = 64, VECTOR_LUMINANCE = 128;
	static public final int POLYGON_GROUP_CLIP = 1;
	/** {@link #GROUP_CLIP} luminance weights, as CSS masking. */
	static public final float LUMINANCE_R = 0.2125f, LUMINANCE_G = 0.7154f, LUMINANCE_B = 0.0721f;
	/** The least {@link #GROUP_CLIP} remap softness, an 8-bit coverage step. */
	static public final float CLIP_SOFTNESS_MIN = 1 / 256f;

	/** Blends numbered after the {@link com.esotericsoftware.spine.BlendMode} ordinals, as GL factors (src color, dst color, src
	 * alpha, dst alpha) and color equation, alpha always adds. With shaders output is premultiplied. A shaderless backend with
	 * straight output uses the straight src color factor in parentheses:
	 * <ul>
	 * <li>normal: ONE (SRC_ALPHA), ONE_MINUS_SRC_ALPHA, ONE, ONE_MINUS_SRC_ALPHA, add.
	 * <li>additive: ONE (SRC_ALPHA), ONE, ZERO, ONE, add. Only with straight colors and for combined groups drawn fully additive,
	 * else it arrives as normal, how additive it is folded into the light alpha or, with {@link RenderConfig#linearColorSpace}, in
	 * the dark alpha.
	 * <li>multiply: DST_COLOR, ONE_MINUS_SRC_ALPHA, ZERO, ONE, add.
	 * <li>multiply2: DST_COLOR, SRC_COLOR, ZERO, ONE, add. The program outputs {@code rgb + (1 - a) / 2} (a straight pipeline
	 * {@code a * rgb + (1 - a) / 2}).
	 * <li>screen: ONE, ONE_MINUS_SRC_COLOR, ZERO, ONE, add.
	 * <li>darken: ONE, ONE, ZERO, ONE, min.
	 * <li>lighten: ONE, ONE, ZERO, ONE, max.
	 * <li>subtract: ONE (SRC_ALPHA), ONE, ZERO, ONE, reverse subtract (dst - src).
	 * <li>exclusion: ONE_MINUS_DST_COLOR, ONE_MINUS_SRC_COLOR, ZERO, ONE, add.
	 * <li>linear burn: ONE (SRC_ALPHA), ONE, ZERO, ONE, reverse subtract. The program outputs {@code a - rgb} (a straight pipeline
	 * {@code 1 - rgb}).
	 * <li>COVERAGE and COMPOSITE: ONE, ONE_MINUS_SRC_ALPHA, ONE, ONE_MINUS_SRC_ALPHA, add.
	 * <li>COVERAGE_INVERSE: ZERO, ONE_MINUS_SRC_ALPHA, ZERO, ONE_MINUS_SRC_ALPHA, add.
	 * <li>MULTIPLY_DST: DST_COLOR, ZERO, DST_ALPHA, ZERO, add.
	 * <li>REPLACE: blending disabled.
	 * <li>BACKDROP: ONE, ONE_MINUS_SRC_ALPHA, ZERO, ONE, add.
	 * </ul>
	 * Modes outside {@link RenderConfig#blendModes} arrive as normal or their fallback. Hidden never arrives. The special blend
	 * modes (darkerColor to luminosity) have no fixed blend and arrive only as a {@link #GROUP_BEGIN}'s blend, or as the preblend
	 * of a {@code BACKDROP} composite: a layer's buffer blended with the backdrop, the content its pass's target held under the
	 * layer, bound as {@code u_paint} at the buffer's texture coordinates. Its blend is BACKDROP, which keeps the target's alpha,
	 * or COMPOSITE for a layer that also draws where the backdrop is transparent. */
	static public final int BLEND_COVERAGE = 27, BLEND_COVERAGE_INVERSE = 28, BLEND_MULTIPLY_DST = 29, BLEND_COMPOSITE = 30,
		BLEND_REPLACE = 31, BLEND_BACKDROP = 32;

	/** Uniform block float offsets, the std140 layout of the programs' {@code Uniforms} block ({@code u_projection}, ...).
	 * Projection maps positions to clip space. Viewport is center x, y, half width, height: {@code window = ndc * zw + xy}. Clip
	 * map is {@code clip uv = window * xy + zw}, for COMPOSITE {@code texture uv * xy + zw}. For COVERAGE, and coverage only
	 * VECTOR draws when remapped (else zeros), it is the {@link #GROUP_CLIP} remap's edge center, softness (0 for none), and
	 * background (the region's cleared value), then the mode (1 when inverse, plus 2 for luminance). Texture map is
	 * COMPOSITE_SCREEN's {@code texture uv = window * xy + zw}, VECTOR's x the data inverse height without {@code BITOPS}. Flags:
	 * x the texture representation (0 straight textures and output, 1 premultiplied, 2 straight premultiplied after sampling), y
	 * preblend (1 lighten, 2 darken, 3 linear burn, 4 multiply2, for a {@code BACKDROP} composite the special
	 * {@link com.esotericsoftware.spine.BlendMode} ordinal, negative when the layer also draws where the backdrop is transparent),
	 * z vector coverage only (1 alpha, 2 luminance, 3 alpha minus luminance) or a {@code BACKDROP} composite's blend amount (0-1),
	 * w vector clip enabled. */
	static public final int UNIFORM_PROJECTION = 0, UNIFORM_VIEWPORT = 16, UNIFORM_CLIP_MAP = 20, UNIFORM_TEXTURE_MAP = 24,
		UNIFORM_FLAGS = 28, UNIFORMS_SIZE = 32;

	static public final int PASS_END_SIZE = 1;

	/** Ends a main pass draw run: the index in {@link #markers}, or -1 after the final run. */
	static public final int RUN_MARKER = 1, RUN_END_SIZE = 2;

	/** {@link RenderConfig.Groups#NESTED}: begins drawing the group into a transparent offscreen, composited at its GROUP_END
	 * tinted by the color pair (a {@link #values} offset) with a {@link com.esotericsoftware.spine.BlendMode} ordinal. A special
	 * blend mode blends with the enclosing group's offscreen, never the host target. Amount is its blend amount (0-255, 255 for
	 * modes without one), applied as {@code spineBlendColor} in blend.inc does. Bounds is the {@link #values} offset of the world
	 * minX, minY, maxX, maxY nothing in the group draws outside. */
	static public final int GROUP_BOUNDS = 1, GROUP_COLOR = 2, GROUP_BLEND = 3, GROUP_AMOUNT = 4, GROUP_BEGIN_SIZE = 5;
	/** Multiplies the open group by clip sources' coverage: the next count commands ({@link #DRAW}s with {@link #GEOMETRY_RASTER}
	 * in the source color with normal blending, or {@link #FILL_PATH}s) drawn into a transparent mask offscreen. Coverage is the
	 * mask's alpha, or with luminance its premultiplied color's luminance ({@link #LUMINANCE_R}), one minus that when inverse,
	 * then with remap (a {@link #values} offset of the edge center and softness, else -1)
	 * {@code clamp((coverage - center) / softness + 0.5, 0, 1)}. A count of 0 is an empty mask. Follows the group's draws, before
	 * its GROUP_END, one per clip of a nested chain. */
	static public final int GROUP_CLIP_INVERSE = 1, GROUP_CLIP_COUNT = 2, GROUP_CLIP_LUMINANCE = 3, GROUP_CLIP_REMAP = 4,
		GROUP_CLIP_SIZE = 5;
	/** Composites the innermost open group. */
	static public final int GROUP_END_SIZE = 1;

	/** {@link RenderConfig.Shapes#PATHS}: fills a world space path ({@link #values} offset, see {@link #PATH_QUADRATICS}) nonzero
	 * with a paint ({@link #values} offset, see {@link #PAINT_SOLID}, -1 is solid white) tinted by the light and dark colors,
	 * blended by a {@link com.esotericsoftware.spine.BlendMode} ordinal. Image is a {@link #PAINT_IMAGE} paint multiplying the
	 * gradient paint, or -1. Texture is the {@link #PAINT_IMAGE} paint's object as {@code ~index}, else {@link #NONE}. Feather is
	 * a {@link #values} offset of strength, offset x, y (world), and inner (0 or 1), or -1. With {@code blur(p)} the path's
	 * coverage blurred by a sigma of {@link #FEATHER_SIGMA} times the strength, and {@code p + offset} the path moved by the
	 * offset, an outer feather's coverage is {@code blur(p + offset)}, an inner feather's is {@code p * (1 - blur(p + offset))},
	 * the shape in place. The paint moves by the offset in both. */
	static public final int FILL_PATH_PATH = 1, FILL_PATH_PAINT = 2, FILL_PATH_TEXTURE = 3, FILL_PATH_BLEND = 4,
		FILL_PATH_LIGHT = 5, FILL_PATH_DARK = 6, FILL_PATH_FEATHER = 7, FILL_PATH_IMAGE = 8, FILL_PATH_SIZE = 9;
	/** Path layout: contour count, then per contour its kind, point count n, and n x,y pairs. Quadratic contours have a start
	 * point then control, end pairs, line contours vertices. Every contour is closed. */
	static public final int PATH_QUADRATICS = 0, PATH_LINES = 1;
	/** Paint layout: kind, then solid r, g, b, a (straight), else a paint space to world 2x3
	 * ({@code world x = a x + b y + tx, y = c x + d y + ty}), then in paint space:
	 * <ul>
	 * <li>LINEAR: x1, y1, x2, y2, tile, stop count n, n stops of position, r, g, b, a (straight, all within 0 to 1, positions
	 * non-decreasing).
	 * <li>RADIAL: cx, cy, radius, tile, stops. FOCAL: cx, cy, radius, fx, fy, tile, stops: two-point conical from a zero radius
	 * circle at the focus, which is inside the circle.
	 * <li>CONIC: cx, cy, dx, dy, stops: t grows counterclockwise (y up) from the direction, 1 at a full turn.
	 * <li>IMAGE: a 2x3 from paint space to s, t (0 to 1 across the region), texture coordinates s0, t0 at s, t 0 and s1, t1 at 1
	 * (either may be the larger), tile s, tile t, then r, g, b, a multiplying the sample. Tiles repeat the region as its own
	 * image.
	 * </ul>
	 */
	static public final int PAINT_SOLID = 0, PAINT_LINEAR = 1, PAINT_RADIAL = 2, PAINT_FOCAL = 3, PAINT_CONIC = 4, PAINT_IMAGE = 5;
	/** Max stops for a gradient paint, normally 16 but possibly rewritten for reflect. */
	static public final int MAX_PAINT_STOPS = 16 * 2 + 2;
	/** Paint tile modes, {@link com.esotericsoftware.spine.vector.Paint.Tile} ordinals. */
	static public final int TILE_CLAMP = 0, TILE_REPEAT = 1, TILE_REFLECT = 2, TILE_NONE = 3;
	/** Gaussian blur sigma per feather strength. */
	static public final float FEATHER_SIGMA = 0.475f;

	/** {@link RenderConfig.PolygonClips#PATH}: intersects the clip with a world space path's nonzero fill ({@link #values}
	 * offset), or with its outside when inverse, until the CLIP_PATH_POP. Clip paths nest inside groups: pushed before draws and
	 * popped before every GROUP_*, RUN_END, and PASS_END. A {@link ScissorAttachment scissor} is a rectangle path outside the
	 * polygon's. */
	static public final int CLIP_PATH_PATH = 1, CLIP_PATH_INVERSE = 2, CLIP_PATH_PUSH_SIZE = 3;
	static public final int CLIP_PATH_POP_SIZE = 1;

	/** Section fields: commands start, main pass start (its PASS_BEGIN), end, marker start and count, run count. */
	static public final int SECTION_COMMANDS = 0, SECTION_MAIN = 1, SECTION_END = 2, SECTION_MARKERS = 3, SECTION_MARKER_COUNT = 4,
		SECTION_RUNS = 5, SECTION_SIZE = 6;

	/** Indices in {@link #objects} of the arenas: {@link #values} and the CPU clipped geometry, refreshed at each emit. */
	static public final int OBJECT_VALUES = 0, OBJECT_CLIP_POSITIONS = 1, OBJECT_CLIP_UVS = 2, OBJECT_CLIP_INDICES = 3;

	/** {@link RenderResources#DATA} texels per row, as vector.frag addresses them. */
	static public final int DATA_WIDTH = 256;
	/** Floats per {@link RenderResources#MESH} vertex: {@code a_position} (vec2), {@code a_local} (vec2), {@code a_slab} (float),
	 * 4 per slab with the static indices 0,1,2,2,3,0 offset by 4 per slab. */
	static public final int MESH_VERTEX_SIZE = 5;

	public int[] commands = emptyi;
	public int commandsSize;
	/** {@link #STATE_SIZE} ints per DRAW state. */
	public int[] states = emptyi;
	public int statesSize;
	/** Uniform blocks, quads, group bounds, paths, paints, and feathers. */
	public float[] values = emptyf;
	public int valuesSize;
	/** CPU clipped output: positions and UVs as float pairs, triangles indexed from each draw's first vertex. */
	public final FloatArray clipPositions = new FloatArray(0), clipUvs = new FloatArray(0);
	public final ShortArray clipIndices = new ShortArray(0);
	/** Arrays and host objects referenced by records: the arenas, then snapshot geometry, textures, attachment UV and index
	 * arrays, and upload arenas. */
	public Object[] objects = new Object[64];
	public int objectsSize;
	public final IntArray sections = new IntArray(SECTION_SIZE);
	/** The first {@link #markerCount} are live, owned by their sections, readable after {@link RenderCompiler#reset()} until the
	 * next sections reuse them. */
	public final Array<Marker> markers = new Array(true, 0, Marker[]::new);
	public int markerCount;

	/** True if the records' light and dark colors are premultiplied: {@link RenderConfig#pmaColors}. */
	public boolean pmaColors;

	/** Markers from {@link #markerCount} up to this are stale but still hold references, until retired. */
	int markersUsed;

	RenderCommands () {
		Object[] objects = this.objects;
		objects[OBJECT_VALUES] = values;
		objects[OBJECT_CLIP_POSITIONS] = clipPositions.items;
		objects[OBJECT_CLIP_UVS] = clipUvs.items;
		objects[OBJECT_CLIP_INDICES] = clipIndices.items;
		objectsSize = 4;
	}

	void clear () {
		commandsSize = 0;
		statesSize = 0;
		valuesSize = 0;
		clipPositions.size = 0;
		clipUvs.size = 0;
		clipIndices.size = 0;
		objectsSize = 4;
		sections.clear();
		markerCount = 0;
	}

	void retireMarkers (boolean all) {
		Marker[] items = markers.items;
		int from = all ? 0 : markerCount;
		for (int i = from, n = markersUsed; i < n; i++)
			items[i].clear();
		markersUsed = from;
	}

	void releaseObjects () {
		Arrays.fill(objects, 4, objects.length, null);
		objectsSize = 4;
	}

	static public int size (int op) {
		return switch (op) {
		case UPLOAD -> UPLOAD_SIZE;
		case PASS_BEGIN -> PASS_BEGIN_SIZE;
		case CLEAR -> CLEAR_SIZE;
		case DRAW -> DRAW_SIZE;
		case PASS_END -> PASS_END_SIZE;
		case RUN_END -> RUN_END_SIZE;
		case GROUP_BEGIN -> GROUP_BEGIN_SIZE;
		case GROUP_CLIP -> GROUP_CLIP_SIZE;
		case GROUP_END -> GROUP_END_SIZE;
		case FILL_PATH -> FILL_PATH_SIZE;
		case CLIP_PATH_PUSH -> CLIP_PATH_PUSH_SIZE;
		case CLIP_PATH_POP -> CLIP_PATH_POP_SIZE;
		default -> throw new IllegalArgumentException("Unknown opcode: " + op);
		};
	}

	/** Returns the index of an object binding, or -1 for a resource id or {@link #NONE}. */
	static public int objectBinding (int binding) {
		return binding < NONE ? ~binding : -1;
	}
}
