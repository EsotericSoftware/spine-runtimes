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

#ifndef Spine_TransformConstraintData_h
#define Spine_TransformConstraintData_h

#include <spine/ConstraintData.h>
#include <spine/PosedData.h>
#include <spine/Array.h>
#include <spine/TransformConstraintPose.h>

namespace spine {
	class BoneData;
	class TransformConstraint;
	class BonePose;
	class TransformConstraintPose;
	class VertexSource;

	class FromProperty;
	class ToProperty;

	/// Source property for a TransformConstraint.
	class SP_API FromProperty : public SpineObject {
		friend class SkeletonBinary;
		friend class SkeletonJson;

	public:
		RTTI_DECL_NOPARENT

		/// The value of this property that corresponds to ToProperty::_offset.
		float _offset;

		/// Constrained properties.
		Array<ToProperty *> _to;

		FromProperty();
		virtual ~FromProperty();

		/// Reads this property from the specified bone.
		/// @param local True to read the local transform, else the world transform.
		/// @param relative True if the source is relative to another bone.
		/// @param origin The source bone's parent, or NULL.
		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) = 0;

		/// When true, the value is an angle that is wrapped to within 180 degrees of the middle of the mapped range.
		virtual bool wrap(bool local) {
			SP_UNUSED(local);
			return false;
		}
	};

	/// Constrained property for a TransformConstraint.
	class SP_API ToProperty : public SpineObject {
		friend class SkeletonBinary;
		friend class SkeletonJson;

	public:
		RTTI_DECL_NOPARENT

		/// The value of this property that corresponds to FromProperty::_offset.
		float _offset;

		/// The value of this property that corresponds to the maximum FromProperty value. Used when clamping.
		float _max;

		/// The scale of the FromProperty value in relation to this property.
		float _scale;

		ToProperty();
		virtual ~ToProperty();

		/// Reads the mix for this property from the specified pose.
		virtual float mix(TransformConstraintPose &pose) = 0;

		/// Applies the value to this property.
		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) = 0;
	};

	class SP_API FromRotate : public FromProperty {
	public:
		RTTI_DECL

		FromRotate() : FromProperty() {
		}

		~FromRotate() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
		virtual bool wrap(bool local) override;
	};

	class SP_API ToRotate : public ToProperty {
	public:
		RTTI_DECL

		ToRotate() : ToProperty() {
		}

		~ToRotate() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromX : public FromProperty {
	public:
		RTTI_DECL

		FromX() : FromProperty() {
		}

		~FromX() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
	};

	class SP_API ToX : public ToProperty {
	public:
		RTTI_DECL

		ToX() : ToProperty() {
		}

		~ToX() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromY : public FromProperty {
	public:
		RTTI_DECL

		FromY() : FromProperty() {
		}

		~FromY() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
	};

	class SP_API ToY : public ToProperty {
	public:
		RTTI_DECL

		ToY() : ToProperty() {
		}

		~ToY() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromScaleX : public FromProperty {
	public:
		RTTI_DECL

		FromScaleX() : FromProperty() {
		}

		~FromScaleX() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
	};

	class SP_API ToScaleX : public ToProperty {
	public:
		RTTI_DECL

		ToScaleX() : ToProperty() {
		}

		~ToScaleX() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromScaleY : public FromProperty {
	public:
		RTTI_DECL

		FromScaleY() : FromProperty() {
		}

		~FromScaleY() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
	};

	class SP_API ToScaleY : public ToProperty {
	public:
		RTTI_DECL

		ToScaleY() : ToProperty() {
		}

		~ToScaleY() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromShearY : public FromProperty {
	public:
		RTTI_DECL

		FromShearY() : FromProperty() {
		}

		~FromShearY() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
	};

	class SP_API ToShearY : public ToProperty {
	public:
		RTTI_DECL

		ToShearY() : ToProperty() {
		}

		~ToShearY() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromDistance : public FromProperty {
	public:
		RTTI_DECL

		FromDistance() : FromProperty() {
		}

		~FromDistance() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
	};

	class SP_API ToDistance : public ToProperty {
	public:
		RTTI_DECL

		ToDistance() : ToProperty() {
		}

		~ToDistance() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	class SP_API FromDirection : public FromProperty {
	public:
		RTTI_DECL

		FromDirection() : FromProperty() {
		}

		~FromDirection() {
		}

		virtual float value(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets) override;
		virtual bool wrap(bool local) override;
	};

	class SP_API ToDirection : public ToProperty {
	public:
		RTTI_DECL

		ToDirection() : ToProperty() {
		}

		~ToDirection() {
		}

		virtual float mix(TransformConstraintPose &pose) override;

		virtual void apply(Skeleton &skeleton, BonePose &bone, float value, float mix, bool local, bool relative, bool additive) override;
	};

	/// Stores the setup pose for a TransformConstraint.
	///
	/// See https://esotericsoftware.com/spine-transform-constraints Transform constraints in the Spine User Guide.
	class SP_API TransformConstraintData : public ConstraintDataGeneric<TransformConstraint, TransformConstraintPose> {
	public:
		RTTI_DECL

		static const int ROTATION;
		static const int X;
		static const int Y;
		static const int SCALEX;
		static const int SCALEY;
		static const int SHEARY;

		friend class SkeletonBinary;
		friend class SkeletonJson;
		friend class TransformConstraint;
		friend class Skeleton;
		friend class TransformConstraintTimeline;

	public:
		explicit TransformConstraintData(const String &name);
		~TransformConstraintData();

		virtual Constraint &create(Skeleton &skeleton) override;

		/// The bones that will be modified by this transform constraint.
		Array<BoneData *> &getBones();

		/// The bone whose world transform will be copied to the constrained bones, or NULL when the getVertexSource() is used.
		BoneData *getSource();
		void setSource(BoneData *source);

		/// When set, the world transform is read from vertices instead of the source bone. Owned by this data.
		VertexSource *getVertexSource();
		void setVertexSource(VertexSource *vertexSource);

		/// When set, the source bone is read relative to this bone, see getLocalSource(). Otherwise distance and direction are
		/// relative to the source bone's parent or the skeleton origin.
		BoneData *getRelativeSource();
		void setRelativeSource(BoneData *relativeSource);

		/// When set, the constrained bones are set relative to this bone, see getLocalTarget(). Otherwise distance and direction are
		/// relative to each constrained bone's parent or the skeleton origin.
		BoneData *getRelativeTarget();
		void setRelativeTarget(BoneData *relativeTarget);

		/// An offset added to the constrained bone rotation.
		float getOffsetRotation();
		void setOffsetRotation(float offsetRotation);

		/// An offset added to the constrained bone X translation.
		float getOffsetX();
		void setOffsetX(float offsetX);

		/// An offset added to the constrained bone Y translation.
		float getOffsetY();
		void setOffsetY(float offsetY);

		/// An offset added to the constrained bone scaleX.
		float getOffsetScaleX();
		void setOffsetScaleX(float offsetScaleX);

		/// An offset added to the constrained bone scaleY.
		float getOffsetScaleY();
		void setOffsetScaleY(float offsetScaleY);

		/// An offset added to the constrained bone shearY.
		float getOffsetShearY();
		void setOffsetShearY(float offsetShearY);

		/// Reads the source bone's local transform instead of its world transform.
		bool getLocalSource();
		void setLocalSource(bool localSource);

		/// Sets the constrained bones' local transforms instead of their world transforms.
		bool getLocalTarget();
		void setLocalTarget(bool localTarget);

		/// Adds the source bone transform to the constrained bones instead of setting it absolutely.
		bool getAdditive();
		void setAdditive(bool additive);

		/// Prevents constrained bones from exceeding the range defined by ToProperty::_offset and ToProperty::_max.
		bool getClamp();
		void setClamp(bool clamp);

		/// When clamped, a percentage (0-1) of half of each property's range, the distance from the limits where the value slows.
		float getSoftness();
		void setSoftness(float softness);

		/// The mapping of transform properties to other transform properties.
		Array<FromProperty *> &getProperties();

		/// Returns the angle wrapped to within 180 degrees of the center.
		static float wrap(float degrees, float center);

		/// Sets out to the bone's world transform relative to another bone, so world FromProperty values and ToProperty values are
		/// relative to it.
		static void relative(Skeleton &skeleton, BonePose &bone, BonePose &relative, bool local, float offsetX, float offsetY, BonePose &out);

		/// Sets the bone's world transform from a pose relative to another bone, the inverse of relative().
		static void world(Skeleton &skeleton, BonePose &pose, BonePose &relative, bool local, BonePose &bone);

		/// Returns the distance or direction of the source bone from the origin.
		static float polar(Skeleton &skeleton, BonePose &source, bool local, bool relative, BonePose *origin, float *offsets, bool distance);

		/// Sets the distance or direction of the bone from the origin.
		static void polar(Skeleton &skeleton, BonePose &bone, float value, bool local, bool relative, bool additive, float mix, bool distance);

		int mapped();

	private:
		Array<BoneData *> _bones;
		BoneData *_source;
		VertexSource *_vertexSource;
		BoneData *_relativeSource, *_relativeTarget;
		float _offsets[6];// [rotation, x, y, scaleX, scaleY, shearY]
		bool _localSource, _localTarget, _additive, _clamp;
		float _softness;
		Array<FromProperty *> _properties;
	};
}

#endif /* Spine_TransformConstraintData_h */
