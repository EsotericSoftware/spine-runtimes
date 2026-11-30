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

package com.esotericsoftware.spine;

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

/** Stores the setup pose for a {@link TransformConstraint}.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-transform-constraints">Transform constraints</a> in the Spine User Guide. */
public class TransformConstraintData extends ConstraintData<TransformConstraint, TransformConstraintPose> {
	static public final int ROTATION = 0, X = 1, Y = 2, SCALEX = 3, SCALEY = 4, SHEARY = 5;

	final Array<BoneData> bones = new Array(true, 0, BoneData[]::new);
	@Null BoneData source;
	@Null VertexSource vertexSource;
	@Null BoneData relativeSource, relativeTarget;
	float[] offsets = new float[6];
	boolean localSource, localTarget, additive, clamp;
	float softness;
	final Array<FromProperty> properties = new Array(true, 1, FromProperty[]::new);

	public TransformConstraintData (String name) {
		super(name, new TransformConstraintPose());
	}

	public TransformConstraint create (Skeleton skeleton) {
		return new TransformConstraint(this, skeleton);
	}

	/** The bones that will be modified by this transform constraint. */
	public Array<BoneData> getBones () {
		return bones;
	}

	/** The bone whose world transform will be copied to the constrained bones, or null when the {@link #getVertexSource()} is
	 * used. */
	public @Null BoneData getSource () {
		return source;
	}

	public void setSource (@Null BoneData source) {
		this.source = source;
	}

	/** When set, the world transform is read from vertices instead of the {@link #getSource() source} bone. */
	public @Null VertexSource getVertexSource () {
		return vertexSource;
	}

	public void setVertexSource (@Null VertexSource vertexSource) {
		this.vertexSource = vertexSource;
	}

	/** When set, the source bone is read relative to this bone, see {@link #getLocalSource()}. Otherwise distance and direction
	 * are relative to the source bone's parent, or the {@link VertexSource#getSlot() slot} bone of a vertex source. */
	public @Null BoneData getRelativeSource () {
		return relativeSource;
	}

	public void setRelativeSource (@Null BoneData relativeSource) {
		this.relativeSource = relativeSource;
	}

	/** When set, the constrained bones are set relative to this bone, see {@link #getLocalTarget()}. Otherwise distance and
	 * direction are relative to each constrained bone's parent. */
	public @Null BoneData getRelativeTarget () {
		return relativeTarget;
	}

	public void setRelativeTarget (@Null BoneData relativeTarget) {
		this.relativeTarget = relativeTarget;
	}

	/** An offset added to the constrained bone rotation. */
	public float getOffsetRotation () {
		return offsets[ROTATION];
	}

	public void setOffsetRotation (float offsetRotation) {
		offsets[ROTATION] = offsetRotation;
	}

	/** An offset added to the constrained bone X translation. */
	public float getOffsetX () {
		return offsets[X];
	}

	public void setOffsetX (float offsetX) {
		offsets[X] = offsetX;
	}

	/** An offset added to the constrained bone Y translation. */
	public float getOffsetY () {
		return offsets[Y];
	}

	public void setOffsetY (float offsetY) {
		offsets[Y] = offsetY;
	}

	/** An offset added to the constrained bone scaleX. */
	public float getOffsetScaleX () {
		return offsets[SCALEX];
	}

	public void setOffsetScaleX (float offsetScaleX) {
		offsets[SCALEX] = offsetScaleX;
	}

	/** An offset added to the constrained bone scaleY. */
	public float getOffsetScaleY () {
		return offsets[SCALEY];
	}

	public void setOffsetScaleY (float offsetScaleY) {
		offsets[SCALEY] = offsetScaleY;
	}

	/** An offset added to the constrained bone shearY. */
	public float getOffsetShearY () {
		return offsets[SHEARY];
	}

	public void setOffsetShearY (float offsetShearY) {
		offsets[SHEARY] = offsetShearY;
	}

	/** Reads the source bone's local transform instead of its world transform. When {@link #relativeSource} is set, rotation,
	 * scale, and shear are read in the relative bone's coordinate system, and this reads the position in it instead of along world
	 * axes from the relative bone. A {@link #vertexSource} has no local transform, so without a relative bone it is read relative
	 * to its slot bone. */
	public boolean getLocalSource () {
		return localSource;
	}

	public void setLocalSource (boolean localSource) {
		this.localSource = localSource;
	}

	/** Sets the constrained bones' local transforms instead of their world transforms. When {@link #relativeTarget} is set,
	 * rotation, scale, and shear are set in the relative bone's coordinate system, and this sets the position in it instead of
	 * along world axes from the relative bone. */
	public boolean getLocalTarget () {
		return localTarget;
	}

	public void setLocalTarget (boolean localTarget) {
		this.localTarget = localTarget;
	}

	/** Adds the source bone transform to the constrained bones instead of setting it absolutely. */
	public boolean getAdditive () {
		return additive;
	}

	public void setAdditive (boolean additive) {
		this.additive = additive;
	}

	/** Prevents constrained bones from exceeding the range defined by {@link ToProperty#offset} and {@link ToProperty#max}, see
	 * {@link #getSoftness()}. */
	public boolean getClamp () {
		return clamp;
	}

	public void setClamp (boolean clamp) {
		this.clamp = clamp;
	}

	/** When {@link #clamp clamped}, a percentage (0-1) of half of each property's range, the distance from the limits where the
	 * value begins to slow. The limit is reached when the value is this distance past it. At 1 the value slows across the whole
	 * range. See {@link com.esotericsoftware.spine.utils.SpineUtils#softClamp(float, float, float, float)}. */
	public float getSoftness () {
		return softness;
	}

	public void setSoftness (float softness) {
		this.softness = softness;
	}

	int mapped () {
		int value = 0;
		FromProperty[] properties = this.properties.items;
		for (int i = 0, n = this.properties.size; i < n; i++) {
			ToProperty[] to = properties[i].to.items;
			for (int ii = 0, nn = properties[i].to.size; ii < nn; ii++) {
				ToProperty property = to[ii];
				if (property instanceof ToRotate)
					value |= 1;
				else if (property instanceof ToX)
					value |= 2;
				else if (property instanceof ToY)
					value |= 4;
				else if (property instanceof ToScaleX)
					value |= 8;
				else if (property instanceof ToScaleY)
					value |= 16;
				else if (property instanceof ToShearY)
					value |= 32;
				else if (property instanceof ToDistance)
					value |= 64;
				else
					value |= 128;
			}
		}
		return value;
	}

	/** The mapping of transform properties to other transform properties. */
	public Array<FromProperty> getProperties () {
		return properties;
	}

	/** Returns the angle wrapped to within 180 degrees of the center. */
	static float wrap (float degrees, float center) {
		return degrees - (float)Math.floor((degrees - center) / 360 + 0.5f) * 360;
	}

	/** Sets {@code out} to the bone's world transform relative to another bone, so world {@link FromProperty} values and
	 * {@link ToProperty} writes are relative to it. Rotation, scale, and shear are in the relative bone's coordinate system. The
	 * position is in the relative bone's coordinate system when local, else along world axes from the relative bone.
	 * @param offsetX Added to the bone position, in the bone's coordinate system. */
	static public void relative (Skeleton skeleton, BonePose bone, BonePose relative, boolean local, float offsetX, float offsetY,
		BonePose out) {
		float sx = skeleton.scaleX, sy = skeleton.scaleY;
		float ra = relative.a, rb = relative.b, rc = relative.c, rd = relative.d, ri = 1 / (ra * rd - rb * rc);
		float a = bone.a, b = bone.b, c = bone.c, d = bone.d;
		out.a = (rd * a - rb * c) * ri * sx;
		out.b = (rd * b - rb * d) * ri * sx;
		out.c = (ra * c - rc * a) * ri * sy;
		out.d = (ra * d - rc * b) * ri * sy;
		float x = offsetX * a + offsetY * b + bone.worldX - relative.worldX;
		float y = offsetX * c + offsetY * d + bone.worldY - relative.worldY;
		if (local) {
			out.worldX = (rd * x - rb * y) * ri * sx;
			out.worldY = (ra * y - rc * x) * ri * sy;
		} else {
			out.worldX = x;
			out.worldY = y;
		}
	}

	/** Sets the bone's world transform from a pose relative to another bone, the inverse of
	 * {@link #relative(Skeleton, BonePose, BonePose, boolean, float, float, BonePose)} without offsets. */
	static public void world (Skeleton skeleton, BonePose pose, BonePose relative, boolean local, BonePose bone) {
		float isx = 1 / skeleton.scaleX, isy = 1 / skeleton.scaleY;
		float ra = relative.a, rb = relative.b, rc = relative.c, rd = relative.d;
		float a = pose.a * isx, b = pose.b * isx, c = pose.c * isy, d = pose.d * isy;
		bone.a = ra * a + rb * c;
		bone.b = ra * b + rb * d;
		bone.c = rc * a + rd * c;
		bone.d = rc * b + rd * d;
		if (local) {
			float x = pose.worldX * isx, y = pose.worldY * isy;
			bone.worldX = ra * x + rb * y + relative.worldX;
			bone.worldY = rc * x + rd * y + relative.worldY;
		} else {
			bone.worldX = pose.worldX + relative.worldX;
			bone.worldY = pose.worldY + relative.worldY;
		}
	}

	/** Returns the distance or direction of the source bone from the origin when relative, else from the origin bone or the
	 * skeleton origin. */
	static float polar (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
		float[] offsets, boolean distance) {
		float x, y;
		if (local) {
			x = source.x + offsets[X];
			y = source.y + offsets[Y];
		} else {
			x = offsets[X] * source.a + offsets[Y] * source.b + source.worldX;
			y = offsets[X] * source.c + offsets[Y] * source.d + source.worldY;
			if (!relative) {
				if (origin != null) {
					x -= origin.worldX;
					y -= origin.worldY;
				} else {
					x -= skeleton.x;
					y -= skeleton.y;
				}
			}
			x /= skeleton.scaleX;
			y /= skeleton.scaleY;
		}
		return distance ? (float)Math.sqrt(x * x + y * y) : atan2(y, x) * radDeg;
	}

	/** Sets the distance or direction of the bone from the origin when relative, else its parent bone or the skeleton origin. */
	static void polar (Skeleton skeleton, BonePose bone, float value, boolean local, boolean relative, boolean additive, float mix,
		boolean distance) {
		float x, y, cx = 0, cy = 0, sx = 1, sy = 1;
		if (local) {
			x = bone.x;
			y = bone.y;
		} else {
			if (!relative) {
				Bone parent = bone.bone.parent;
				if (parent != null) {
					cx = parent.appliedPose.worldX;
					cy = parent.appliedPose.worldY;
				} else {
					cx = skeleton.x;
					cy = skeleton.y;
				}
			}
			sx = skeleton.scaleX;
			sy = skeleton.scaleY;
			x = (bone.worldX - cx) / sx;
			y = (bone.worldY - cy) / sy;
		}
		float length = (float)Math.sqrt(x * x + y * y);
		if (distance) {
			float s = length + (additive ? value : value - length) * mix;
			if (length < epsilon) {
				x = s;
				y = 0;
			} else {
				s /= length;
				x *= s;
				y *= s;
			}
		} else {
			if (length < epsilon) return;
			float r = atan2(y, x);
			value *= degRad;
			if (!additive) {
				value -= r;
				value -= (float)Math.floor(value * invPI2 + 0.5f) * PI2;
			}
			r += value * mix;
			x = cos(r) * length;
			y = sin(r) * length;
		}
		if (local) {
			bone.x = x;
			bone.y = y;
		} else {
			bone.worldX = cx + x * sx;
			bone.worldY = cy + y * sy;
		}
	}

	/** Source property for a {@link TransformConstraint}. */
	static abstract public class FromProperty {
		/** The value of this property that corresponds to {@link ToProperty#offset}. */
		public float offset;

		/** Constrained properties. */
		public final Array<ToProperty> to = new Array(true, 1, ToProperty[]::new);

		/** Reads this property from the specified bone.
		 * @param relative True when the source was converted by
		 *           {@link TransformConstraintData#relative(Skeleton, BonePose, BonePose, boolean, float, float, BonePose)} and
		 *           local is false. The origin is the center for distance and direction.
		 * @param origin When not local or relative, distance and direction are from this pose, or the skeleton origin when null.
		 *           Usually the source bone's parent. */
		abstract public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets);

		/** When true, the value is an angle that is wrapped to within 180 degrees of the middle of the mapped range. */
		public boolean wrap (boolean local) {
			return false;
		}
	}

	/** Constrained property for a {@link TransformConstraint}. */
	static abstract public class ToProperty {
		/** The value of this property that corresponds to {@link FromProperty#offset}. */
		public float offset;

		/** The value of this property that corresponds to the maximum {@link FromProperty} value. Used when
		 * {@link TransformConstraintData#clamp clamped} and to wrap angles. */
		public float max;

		/** The scale of the {@link FromProperty} value in relation to this property. */
		public float scale;

		/** Reads the mix for this property from the specified pose. */
		abstract public float mix (TransformConstraintPose pose);

		/** Applies the value to this property.
		 * @param mix A percentage (unbounded) that controls the mix between the current and new value.
		 * @param relative True when the bone was converted by
		 *           {@link TransformConstraintData#relative(Skeleton, BonePose, BonePose, boolean, float, float, BonePose)} and
		 *           local is false. The origin is the center for distance and direction. */
		abstract public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive);
	}

	static public class FromRotate extends FromProperty {
		public boolean wrap (boolean local) {
			return !local;
		}

		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			if (local) return source.rotation + offsets[ROTATION];
			float sx = skeleton.scaleX, sy = skeleton.scaleY;
			float value = atan2(source.c / sy, source.a / sx) * radDeg
				+ ((source.a * source.d - source.b * source.c) * sx * sy > 0 ? offsets[ROTATION] : -offsets[ROTATION]);
			return value;
		}
	}

	static public class ToRotate extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixRotate;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			if (local)
				bone.rotation += (additive ? value : value - bone.rotation) * mix;
			else {
				float sx = skeleton.scaleX, sy = skeleton.scaleY, ix = 1 / sx, iy = 1 / sy;
				float a = bone.a * ix, b = bone.b * ix, c = bone.c * iy, d = bone.d * iy;
				value *= degRad;
				if (!additive) value -= atan2(c, a);
				if (value > PI)
					value -= PI2;
				else if (value < -PI) //
					value += PI2;
				value *= mix;
				float cos = cos(value), sin = sin(value);
				bone.a = (cos * a - sin * c) * sx;
				bone.b = (cos * b - sin * d) * sx;
				bone.c = (sin * a + cos * c) * sy;
				bone.d = (sin * b + cos * d) * sy;
			}
		}
	}

	static public class FromX extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			return local ? source.x + offsets[X] : (offsets[X] * source.a + offsets[Y] * source.b + source.worldX) / skeleton.scaleX;
		}
	}

	static public class ToX extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixX;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			if (local)
				bone.x += (additive ? value : value - bone.x) * mix;
			else {
				if (!additive) value -= bone.worldX / skeleton.scaleX;
				bone.worldX += value * mix * skeleton.scaleX;
			}
		}
	}

	static public class FromY extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			return local ? source.y + offsets[Y] : (offsets[X] * source.c + offsets[Y] * source.d + source.worldY) / skeleton.scaleY;
		}
	}

	static public class ToY extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixY;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			if (local)
				bone.y += (additive ? value : value - bone.y) * mix;
			else {
				if (!additive) value -= bone.worldY / skeleton.scaleY;
				bone.worldY += value * mix * skeleton.scaleY;
			}
		}
	}

	static public class FromScaleX extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			if (local) return source.scaleX + offsets[SCALEX];
			float a = source.a / skeleton.scaleX, c = source.c / skeleton.scaleY;
			return (float)Math.sqrt(a * a + c * c) + offsets[SCALEX];
		}
	}

	static public class ToScaleX extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixScaleX;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			if (local) {
				if (additive)
					bone.scaleX *= 1 + (value - 1) * mix;
				else if (bone.scaleX != 0) //
					bone.scaleX += (value - bone.scaleX) * mix;
			} else if (additive) {
				float s = 1 + (value - 1) * mix;
				bone.a *= s;
				bone.c *= s;
			} else {
				float a = bone.a / skeleton.scaleX, c = bone.c / skeleton.scaleY, s = (float)Math.sqrt(a * a + c * c);
				if (s != 0) {
					s = 1 + (value - s) * mix / s;
					bone.a *= s;
					bone.c *= s;
				}
			}
		}
	}

	static public class FromScaleY extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			if (local) return source.scaleY + offsets[SCALEY];
			float b = source.b / skeleton.scaleX, d = source.d / skeleton.scaleY;
			return (float)Math.sqrt(b * b + d * d) + offsets[SCALEY];
		}
	}

	static public class ToScaleY extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixScaleY;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			if (local) {
				if (additive)
					bone.scaleY *= 1 + (value - 1) * mix;
				else if (bone.scaleY != 0) //
					bone.scaleY += (value - bone.scaleY) * mix;
			} else if (additive) {
				float s = 1 + (value - 1) * mix;
				bone.b *= s;
				bone.d *= s;
			} else {
				float b = bone.b / skeleton.scaleX, d = bone.d / skeleton.scaleY, s = (float)Math.sqrt(b * b + d * d);
				if (s != 0) {
					s = 1 + (value - s) * mix / s;
					bone.b *= s;
					bone.d *= s;
				}
			}
		}
	}

	static public class FromShearY extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			if (local) return source.shearY + offsets[SHEARY];
			float ix = 1 / skeleton.scaleX, iy = 1 / skeleton.scaleY;
			return (atan2(source.d * iy, source.b * ix) - atan2(source.c * iy, source.a * ix)) * radDeg - 90 + offsets[SHEARY];
		}
	}

	static public class ToShearY extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixShearY;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			if (local) {
				if (!additive) value -= bone.shearY;
				bone.shearY += value * mix;
			} else {
				float sx = skeleton.scaleX, sy = skeleton.scaleY, b = bone.b / sx, d = bone.d / sy, by = atan2(d, b);
				value = (value + 90) * degRad;
				if (additive)
					value -= PI / 2;
				else {
					value -= by - atan2(bone.c / sy, bone.a / sx);
					if (value > PI)
						value -= PI2;
					else if (value < -PI) //
						value += PI2;
				}
				value = by + value * mix;
				float s = (float)Math.sqrt(b * b + d * d);
				bone.b = cos(value) * s * sx;
				bone.d = sin(value) * s * sy;
			}
		}
	}

	/** The distance from the relative bone, else the parent bone or skeleton origin. */
	static public class FromDistance extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			return polar(skeleton, source, local, relative, origin, offsets, true);
		}
	}

	/** The distance from the relative bone, else the parent bone or skeleton origin, keeping the direction. */
	static public class ToDistance extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixDistance;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			polar(skeleton, bone, value, local, relative, additive, mix, true);
		}
	}

	/** The direction in degrees from the relative bone, else the parent bone or skeleton origin. */
	static public class FromDirection extends FromProperty {
		public float value (Skeleton skeleton, BonePose source, boolean local, boolean relative, @Null BonePose origin,
			float[] offsets) {
			return polar(skeleton, source, local, relative, origin, offsets, false);
		}

		public boolean wrap (boolean local) {
			return true;
		}
	}

	/** The direction in degrees from the relative bone, else the parent bone or skeleton origin, keeping the distance. */
	static public class ToDirection extends ToProperty {
		public float mix (TransformConstraintPose pose) {
			return pose.mixDirection;
		}

		public void apply (Skeleton skeleton, BonePose bone, float value, float mix, boolean local, boolean relative,
			boolean additive) {
			polar(skeleton, bone, value, local, relative, additive, mix, false);
		}
	}
}
