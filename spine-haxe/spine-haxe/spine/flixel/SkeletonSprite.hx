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

package spine.flixel;

import flixel.util.FlxDirectionFlags;
import flixel.math.FlxRect;
import flixel.FlxCamera;
import flixel.FlxBasic;
import flixel.util.FlxAxes;
import flixel.group.FlxGroup.FlxTypedGroup;
import spine.boundsprovider.SetupPoseBoundsProvider;
import spine.boundsprovider.BoundsProvider;
import openfl.geom.Point;
import flixel.math.FlxPoint;
import flixel.math.FlxMatrix;
import spine.TextureRegion;
import flixel.FlxG;
import flixel.FlxObject;
import flixel.util.FlxColor;
import spine.MathUtils;
import openfl.Vector;
import spine.Bone;
import spine.Skeleton;
import spine.SkeletonData;
import spine.Slot;
import spine.animation.AnimationState;
import spine.animation.AnimationStateData;
import spine.attachments.MeshAttachment;
import spine.attachments.RegionAttachment;
import spine.attachments.ClippingAttachment;
import spine.flixel.SkeletonMesh;

/** A FlxObject that draws a skeleton. The animation state and skeleton must be updated each frame. */
class SkeletonSprite extends FlxTypedGroup<FlxObject> {
	public var skeleton(default, null):Skeleton;
	public var state(default, null):AnimationState;
	public var stateData(default, null):AnimationStateData;
	public var beforeUpdateWorldTransforms:SkeletonSprite->Void = function(_) {};
	public var afterUpdateWorldTransforms:SkeletonSprite->Void = function(_) {};

	private var _physicsPositionInheritanceFactorX:Float = 1;
	private var _physicsPositionInheritanceFactorY:Float = 1;
	private var _physicsRotationInheritanceFactor:Float = 1;
	private var hasLastPhysicsTransform:Bool = false;
	private var lastPhysicsX:Float = 0;
	private var lastPhysicsY:Float = 0;
	private var lastPhysicsRotation:Float = 0;
	private final currentPhysicsPosition:Array<Float> = [0., 0.];
	private final lastPhysicsPosition:Array<Float> = [0., 0.];

	/** Scales how much horizontal translation of this Flixel object is inherited by skeleton physics constraints. */
	public var physicsPositionInheritanceFactorX(get, never):Float;

	private function get_physicsPositionInheritanceFactorX():Float {
		return _physicsPositionInheritanceFactorX;
	}

	/** Scales how much vertical translation of this Flixel object is inherited by skeleton physics constraints. */
	public var physicsPositionInheritanceFactorY(get, never):Float;

	private function get_physicsPositionInheritanceFactorY():Float {
		return _physicsPositionInheritanceFactorY;
	}

	/** Sets how much translation of this Flixel object is inherited by skeleton physics constraints.
	 * The default is (1, 1), which applies object translation normally. Use (0, 0) to prevent object translation from affecting
	 * physics constraints. */
	public function setPhysicsPositionInheritanceFactor(x:Float, y:Float):Void {
		var wasDisabled = _physicsPositionInheritanceFactorX == 0 && _physicsPositionInheritanceFactorY == 0;
		var isEnabled = x != 0 || y != 0;
		_physicsPositionInheritanceFactorX = x;
		_physicsPositionInheritanceFactorY = y;
		if (wasDisabled && isEnabled)
			resetPhysicsPosition();
	}

	/** Scales how much rotation of this Flixel object is inherited by skeleton physics constraints.
	 * The default is 1, which applies object rotation normally. Use 0 to prevent object rotation from affecting physics constraints. */
	public var physicsRotationInheritanceFactor(get, set):Float;

	private function get_physicsRotationInheritanceFactor():Float {
		return _physicsRotationInheritanceFactor;
	}

	private function set_physicsRotationInheritanceFactor(value:Float):Float {
		var wasDisabled = _physicsRotationInheritanceFactor == 0;
		_physicsRotationInheritanceFactor = value;
		if (wasDisabled && value != 0)
			resetPhysicsRotation();
		return _physicsRotationInheritanceFactor;
	}

	public static var clipper(default, never):SkeletonClipping = new SkeletonClipping();

	public var offsetX = .0;
	public var offsetY = .0;
	public var alpha = 1.; // TODO: clamp
	public var color:FlxColor = 0xffffff;
	public var flipX(default, set):Bool = false;
	public var flipY(default, set):Bool = false;
	public var antialiasing:Bool = true;

	public var boundsProvider:BoundsProvider;

	public var angle(default, set) = 0.;
	public var x(default, set) = 0.;
	public var y(default, set) = 0.;
	public var width(get, set):Float;
	public var height(get, set):Float;

	/** The bounds of the gameobject. */
	public var bounds(get, never):Rectangle;

	@:isVar
	public var scale(never, set):FlxPoint;
	@:isVar
	public var scaleX(get, set):Float = 1;
	@:isVar
	public var scaleY(get, set):Float = 1;

	var _tempVertices:Array<Float> = new Array<Float>();
	var _quadTriangles:Array<Int>;
	var _meshes(default, null):Array<SkeletonMesh> = new Array<SkeletonMesh>();

	private var _tempMatrix = new FlxMatrix();
	private var _tempPoint = new Point();
	private var _tempPointFlip = [.0, .0];
	private var __bounds = new openfl.geom.Rectangle();
	private var __objectBounds = new FlxObject();

	private static var QUAD_INDICES:Array<Int> = [0, 1, 2, 2, 3, 0];

	/** Creates an uninitialized SkeletonSprite. The renderer, skeleton, and animation state must be set before use. */
	public function new(skeletonData:SkeletonData, animationStateData:AnimationStateData = null, ?boundsProvider:BoundsProvider) {
		super(1);
		Bone.yDown = true;
		skeleton = new Skeleton(skeletonData);
		skeleton.updateWorldTransform(Physics.update);
		state = new AnimationState(animationStateData != null ? animationStateData : new AnimationStateData(skeletonData));
		// setBoundingBox();
		this.boundsProvider = boundsProvider ?? new SetupPoseBoundsProvider();
		this.calculateBounds();
		add(__objectBounds);
	}

	// TODO: this changes the scale
	// public function setSize(width:Float, height:Float):Void {
	// 	this.width = width;
	// 	this.height = height;
	// }
	// ============================================================
	// DEBUG METHODS (if FLX_DEBUG)
	// ============================================================
	#if FLX_DEBUG
	public function drawDebug():Void {
		__objectBounds.drawDebug();
	}

	public function drawDebugOnCamera(camera:FlxCamera):Void {
		__objectBounds.drawDebugOnCamera(camera);
	}
	#end

	// ============================================================
	// SKELETON SPRITE METHODS
	// ============================================================
	public function calculateBounds() {
		this.boundsProvider.calculateBounds(this, __bounds);
		__objectBounds.setPosition(x + __bounds.x, y + __bounds.y);
		__objectBounds.setSize(__bounds.width, __bounds.height);
	}

	function renderMeshes():Void {
		var clipper:SkeletonClipping = SkeletonSprite.clipper;
		var drawOrder:Array<Slot> = skeleton.drawOrder.appliedPose;
		var attachmentColor:spine.Color;
		var mesh:SkeletonMesh = null;
		var numVertices:Int;
		var numFloats:Int;
		var triangles:Array<Int> = null;
		var uvs:Array<Float>;
		var twoColorTint:Bool = false;
		var vertexSize:Int = twoColorTint ? 12 : 8;
		_tempMatrix = getTransformMatrix();
		for (slot in drawOrder) {
			// no two tint color support and tint is passed as parameter to mesh, so vertex size is 2
			// var clippedVertexSize = clipper.isClipping() ? 2 : vertexSize;
			var clippedVertexSize = 2;
			if (!slot.bone.active) {
				clipper.clipEnd(slot);
				continue;
			}

			var worldVertices:Array<Float> = _tempVertices;
			var pose = slot.appliedPose;
			var attachment = pose.attachment;
			if (Std.isOfType(attachment, RegionAttachment)) {
				var region:RegionAttachment = cast(attachment, RegionAttachment);
				numVertices = 4;
				numFloats = clippedVertexSize << 2;
				if (numFloats > worldVertices.length)
					worldVertices.resize(numFloats);
				var sequence = region.sequence;
				var sequenceIndex = sequence.resolveIndex(pose);
				region.computeWorldVertices(slot, sequence.offsets[sequenceIndex], worldVertices, 0, clippedVertexSize);

				mesh = getFlixelMeshFromRendererAttachment(region);
				mesh.graphic = sequence.regions[sequenceIndex].texture;
				triangles = QUAD_INDICES;
				uvs = sequence.getUVs(sequenceIndex);
				attachmentColor = region.color;
			} else if (Std.isOfType(attachment, MeshAttachment)) {
				var meshAttachment:MeshAttachment = cast(attachment, MeshAttachment);
				numVertices = meshAttachment.worldVerticesLength >> 1;
				numFloats = numVertices * clippedVertexSize; // 8 for now because I'm excluding clipping
				if (numFloats > worldVertices.length) {
					worldVertices.resize(numFloats);
				}
				meshAttachment.computeWorldVertices(skeleton, slot, 0, meshAttachment.worldVerticesLength, worldVertices, 0, clippedVertexSize);

				var sequence = meshAttachment.sequence;
				var sequenceIndex = sequence.resolveIndex(pose);
				mesh = getFlixelMeshFromRendererAttachment(meshAttachment);
				mesh.graphic = sequence.regions[sequenceIndex].texture;
				triangles = meshAttachment.triangles;
				uvs = sequence.getUVs(sequenceIndex);
				attachmentColor = meshAttachment.color;
			} else if (Std.isOfType(attachment, ClippingAttachment)) {
				var clip:ClippingAttachment = cast(attachment, ClippingAttachment);
				clipper.clipEnd(slot);
				clipper.clipStart(skeleton, slot, clip);
				continue;
			} else {
				clipper.clipEnd(slot);
				continue;
			}

			if (mesh != null) {
				// cannot use directly mesh.color.setRGBFloat otherwise the setter won't be called and transfor color not set
				mesh.color = FlxColor.fromRGBFloat(skeleton.color.r * pose.color.r * attachmentColor.r * color.redFloat,
					skeleton.color.g * pose.color.g * attachmentColor.g * color.greenFloat,
					skeleton.color.b * pose.color.b * attachmentColor.b * color.blueFloat, 1);
				mesh.alpha = skeleton.color.a * pose.color.a * attachmentColor.a * alpha;

				if (clipper.isClipping() && clipper.clipTriangles(worldVertices, triangles, triangles.length, uvs)) {
					mesh.indices = Vector.ofArray(clipper.clippedTriangles);
					mesh.uvtData = Vector.ofArray(clipper.clippedUvs);
					if (angle == 0) {
						mesh.vertices = Vector.ofArray(clipper.clippedVertices);
						mesh.x = x + offsetX;
						mesh.y = y + offsetY;
					} else {
						var i = 0;
						mesh.vertices.length = clipper.clippedVertices.length;
						while (i < mesh.vertices.length) {
							_tempPoint.setTo(clipper.clippedVertices[i], clipper.clippedVertices[i + 1]);
							_tempPoint = _tempMatrix.transformPoint(_tempPoint);
							mesh.vertices[i] = _tempPoint.x;
							mesh.vertices[i + 1] = _tempPoint.y;
							i += 2;
						}
					}
				} else {
					var n = numFloats;
					var i = 0;
					mesh.vertices.length = numVertices;
					while (i < n) {
						if (angle == 0) {
							mesh.vertices[i] = worldVertices[i];
							mesh.vertices[i + 1] = worldVertices[i + 1];
						} else {
							_tempPoint.setTo(worldVertices[i], worldVertices[i + 1]);
							_tempPoint = _tempMatrix.transformPoint(_tempPoint);
							mesh.vertices[i] = _tempPoint.x;
							mesh.vertices[i + 1] = _tempPoint.y;
						}
						i += 2;
					}
					if (angle == 0) {
						mesh.x = x + offsetX;
						mesh.y = y + offsetY;
					}
					mesh.indices = Vector.ofArray(triangles);
					mesh.uvtData = Vector.ofArray(uvs);
				}

				mesh.antialiasing = antialiasing;
				mesh.blend = SpineTexture.toFlixelBlending(slot.data.blendMode);
				// x/y position works for mesh, but angle does not work.
				// if the transformation matrix is moved into the FlxStrip draw and used there
				// we can just put vertices without doing any transformation
				// mesh.x = x + offsetX;
				// mesh.y = y + offsetY;
				// mesh.angle = angle;
				mesh.draw();
			}

			clipper.clipEnd(slot);
		}
		clipper.clipEnd();
	}

	private function getTransformMatrix():FlxMatrix {
		_tempMatrix.identity();
		// scale is connected to the skeleton scale - no need to rescale
		// _tempMatrix.scale(1, 1);
		_tempMatrix.rotate(angle * Math.PI / 180);
		_tempMatrix.translate(x + offsetX, y + offsetY);
		return _tempMatrix;
	}

	public function skeletonToHaxeWorldCoordinates(point:Array<Float>):Void {
		var transform = getTransformMatrix();
		var a = transform.a,
			b = transform.b,
			c = transform.c,
			d = transform.d,
			tx = transform.tx,
			ty = transform.ty;
		var x = point[0];
		var y = point[1];
		point[0] = x * a + y * c + tx;
		point[1] = x * b + y * d + ty;
	}

	public function haxeWorldCoordinatesToSkeleton(point:Array<Float>):Void {
		var transform = getTransformMatrix().invert();
		var a = transform.a,
			b = transform.b,
			c = transform.c,
			d = transform.d,
			tx = transform.tx,
			ty = transform.ty;
		var x = point[0];
		var y = point[1];
		point[0] = x * a + y * c + tx;
		point[1] = x * b + y * d + ty;
	}

	/** Resets the position used for calculating inherited physics translation. */
	public function resetPhysicsPosition():Void {
		var transform = getTransformMatrix();
		lastPhysicsX = transform.tx;
		lastPhysicsY = transform.ty;
		if (!hasLastPhysicsTransform)
			lastPhysicsRotation = getPhysicsRotation();
		hasLastPhysicsTransform = true;
	}

	/** Resets the rotation used for calculating inherited physics rotation. */
	public function resetPhysicsRotation():Void {
		var transform = getTransformMatrix();
		lastPhysicsRotation = getPhysicsRotation();
		if (!hasLastPhysicsTransform) {
			lastPhysicsX = transform.tx;
			lastPhysicsY = transform.ty;
		}
		hasLastPhysicsTransform = true;
	}

	/** Resets the transform used for calculating inherited physics translation and rotation. */
	public function resetPhysicsTransform():Void {
		resetPhysicsPosition();
		resetPhysicsRotation();
	}

	private function applyTransformMovementToPhysics():Void {
		var transform = getTransformMatrix();
		var currentX = transform.tx;
		var currentY = transform.ty;
		var currentRotation = getPhysicsRotation();
		if (hasLastPhysicsTransform) {
			applyPositionMovementToPhysics(currentX, currentY);
			applyRotationMovementToPhysics(currentRotation);
		}
		setLastPhysicsTransform(currentX, currentY, currentRotation);
	}

	private function applyPositionMovementToPhysics(currentX:Float, currentY:Float):Void {
		if (_physicsPositionInheritanceFactorX == 0 && _physicsPositionInheritanceFactorY == 0)
			return;

		currentPhysicsPosition[0] = currentX;
		currentPhysicsPosition[1] = currentY;
		haxeWorldCoordinatesToSkeleton(currentPhysicsPosition);

		lastPhysicsPosition[0] = lastPhysicsX;
		lastPhysicsPosition[1] = lastPhysicsY;
		haxeWorldCoordinatesToSkeleton(lastPhysicsPosition);

		skeleton.physicsTranslate((currentPhysicsPosition[0] - lastPhysicsPosition[0]) * _physicsPositionInheritanceFactorX,
			(currentPhysicsPosition[1] - lastPhysicsPosition[1]) * _physicsPositionInheritanceFactorY);
	}

	private function applyRotationMovementToPhysics(currentRotation:Float):Void {
		var rotationFactor = _physicsRotationInheritanceFactor;
		if (rotationFactor == 0)
			return;
		skeleton.physicsRotate(0, 0, getRotationDelta(currentRotation, lastPhysicsRotation) * rotationFactor);
	}

	private function setLastPhysicsTransform(x:Float, y:Float, rotation:Float):Void {
		lastPhysicsX = x;
		lastPhysicsY = y;
		lastPhysicsRotation = rotation;
		hasLastPhysicsTransform = true;
	}

	private function getPhysicsRotation():Float {
		var transform = getTransformMatrix();
		return Math.atan2(transform.b, transform.a) * MathUtils.radDeg;
	}

	private function getRotationDelta(current:Float, previous:Float):Float {
		var delta = current - previous;
		delta = (delta + 180) % 360 - 180;
		return delta < -180 ? delta + 360 : delta;
	}

	public function haxeWorldCoordinatesToBone(point:Array<Float>, bone:Bone):Void {
		this.haxeWorldCoordinatesToSkeleton(point);
		var parentBone = bone.parent;
		if (parentBone != null) {
			parentBone.appliedPose.worldToLocal(point);
		} else {
			bone.appliedPose.worldToLocal(point);
		}
	}

	private function getFlixelMeshFromRendererAttachment(region:RenderedAttachment) {
		if (region.rendererObject == null) {
			var skeletonMesh = new SkeletonMesh();
			region.rendererObject = skeletonMesh;
			skeletonMesh.exists = false;
			_meshes.push(skeletonMesh);
		}
		return region.rendererObject;
	}

	function set_flipX(value:Bool):Bool {
		if (value != flipX) {
			skeleton.scaleX = -skeleton.scaleX;
			this.calculateBounds();
		}
		return flipX = value;
	}

	function set_flipY(value:Bool):Bool {
		if (value != flipY) {
			skeleton.scaleY = -skeleton.scaleY * Bone.yDir;
			this.calculateBounds();
		}
		return flipY = value;
	}

	function set_scale(value:FlxPoint):FlxPoint {
		scaleX = value.x;
		scaleY = value.y;
		return value;
	}

	function get_scaleX():Float {
		return skeleton.scaleX;
	}

	function set_scaleX(value:Float):Float {
		skeleton.scaleX = value;
		this.calculateBounds();
		return value;
	}

	function get_scaleY():Float {
		return skeleton.scaleY * Bone.yDir;
	}

	function set_scaleY(value:Float):Float {
		skeleton.scaleY = value;
		this.calculateBounds();
		return value;
	}

	function set_angle(value:Float):Float {
		__objectBounds.angle = value;
		return angle = value;
	}

	function set_x(value:Float):Float {
		__objectBounds.x = __bounds.x + value;
		return x = value;
	}

	function set_y(value:Float):Float {
		__objectBounds.y = __bounds.y + value;
		return y = value;
	}

	function get_height():Float {
		return __bounds.height;
	}

	function get_width():Float {
		return __bounds.width;
	}

	function set_width(value:Float):Float {
		var scale = value / __bounds.width;
		scaleX *= scale;
		return __bounds.width;
	}

	function set_height(value:Float):Float {
		var scale = value / __bounds.height;
		scaleY *= scale;
		return __bounds.height;
	}

	function get_bounds():Rectangle {
		var bounds = new Rectangle();
		bounds.x = __objectBounds.x;
		bounds.y = __objectBounds.y;
		bounds.width = __objectBounds.width;
		bounds.height = __objectBounds.height;
		return bounds;
	}

	// ============================================================
	// OVERRIDE METHODS FROM FlxBasic
	// ============================================================

	override public function update(elapsed:Float):Void {
		super.update(elapsed);
		state.update(elapsed);
		state.apply(skeleton);
		applyTransformMovementToPhysics();
		this.beforeUpdateWorldTransforms(this);
		skeleton.update(elapsed);
		skeleton.updateWorldTransform(Physics.update);
		this.afterUpdateWorldTransforms(this);
	}

	override public function draw():Void {
		if (alpha == 0)
			return;

		renderMeshes();

		#if FLX_DEBUG
		if (FlxG.debugger.drawDebug)
			__objectBounds.drawDebug();
		#end
	}

	override public function destroy():Void {
		state.clearListeners();
		state = null;
		skeleton = null;

		_tempVertices = null;
		_quadTriangles = null;
		_tempMatrix = null;
		_tempPoint = null;

		if (_meshes != null) {
			for (mesh in _meshes)
				mesh.destroy();
			_meshes = null;
		}

		super.destroy();
	}

	// ============================================================
	// OVERLAP/COLLISION METHODS
	// ============================================================

	public function overlaps(objectOrGroup:FlxBasic, inScreenSpace:Bool = false, ?camera:FlxCamera):Bool {
		return __objectBounds.overlaps(objectOrGroup, inScreenSpace, camera);
	}

	public function overlapsAt(x:Float, y:Float, objectOrGroup:FlxBasic, inScreenSpace = false, ?camera:FlxCamera):Bool {
		return __objectBounds.overlapsAt(x, y, objectOrGroup, inScreenSpace, camera);
	}

	public function overlapsPoint(point:FlxPoint, inScreenSpace = false, ?camera:FlxCamera):Bool {
		return __objectBounds.overlapsPoint(point, inScreenSpace, camera);
	}

	// ============================================================
	// BOUNDS/POSITION METHODS
	// ============================================================

	public function inWorldBounds():Bool {
		return __objectBounds.inWorldBounds();
	}

	public function getScreenPosition(?result:FlxPoint, ?camera:FlxCamera):FlxPoint {
		return __objectBounds.getScreenPosition(result, camera);
	}

	public function getPosition(?result:FlxPoint):FlxPoint {
		return __objectBounds.getPosition(result);
	}

	public function getMidpoint(?point:FlxPoint):FlxPoint {
		return __objectBounds.getMidpoint(point);
	}

	public function getHitbox(?rect:FlxRect):FlxRect {
		return __objectBounds.getHitbox(rect);
	}

	public function getRotatedBounds(?newRect:FlxRect):FlxRect {
		return __objectBounds.getRotatedBounds(newRect);
	}

	// ============================================================
	// STATE METHODS
	// ============================================================

	public function reset(x:Float, y:Float):Void {
		__objectBounds.reset(x, y);
	}

	public function isOnScreen(?camera:FlxCamera):Bool {
		return __objectBounds.isOnScreen(camera);
	}

	public function isPixelPerfectRender(?camera:FlxCamera):Bool {
		return __objectBounds.isPixelPerfectRender(camera);
	}

	public function isTouching(direction:FlxDirectionFlags):Bool {
		return __objectBounds.isTouching(direction);
	}

	public function justTouched(direction:FlxDirectionFlags):Bool {
		return __objectBounds.justTouched(direction);
	}

	// ============================================================
	// UTILITY METHODS
	// ============================================================

	public inline function screenCenter(axes:FlxAxes = XY):SkeletonSprite {
		if (axes.x)
			x = (FlxG.width - __bounds.width) / 2 - __bounds.x;

		if (axes.y)
			y = (FlxG.height - __bounds.height) / 2 - __bounds.y;

		return this;
	}

	public function setPosition(x = 0.0, y = 0.0):Void {
		this.x = x;
		this.y = y;
	}

	public function setSize(width:Float, height:Float):Void {
		this.width = width;
		this.height = height;
	}
}

typedef RenderedAttachment = {
	var rendererObject:Dynamic;
}
