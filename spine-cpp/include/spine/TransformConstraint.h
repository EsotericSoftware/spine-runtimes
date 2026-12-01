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

#ifndef Spine_TransformConstraint_h
#define Spine_TransformConstraint_h

#include <spine/Constraint.h>
#include <spine/TransformConstraintData.h>
#include <spine/BonePose.h>
#include <spine/TransformConstraintPose.h>
#include <spine/Array.h>

namespace spine {
	class Skeleton;
	class Bone;
	class BonePose;
	class Slot;

	// Non-exported base class that inherits from the template
	class TransformConstraintBase : public ConstraintGeneric<TransformConstraint, TransformConstraintData, TransformConstraintPose> {
	public:
		TransformConstraintBase(TransformConstraintData &data)
			: ConstraintGeneric<TransformConstraint, TransformConstraintData, TransformConstraintPose>(data) {
		}
	};

	/// Adjusts the world transform of the constrained bones to match that of the source bone.
	///
	/// See https://esotericsoftware.com/spine-transform-constraints Transform constraints in the Spine User Guide.
	class SP_API TransformConstraint : public TransformConstraintBase {
		friend class Skeleton;
		friend class TransformConstraintTimeline;

	public:
		RTTI_DECL

		TransformConstraint(TransformConstraintData &data, Skeleton &skeleton);

		virtual TransformConstraint &copy(Skeleton &skeleton) override;

		/// Applies the constraint to the constrained bones.
		/// Applies the constraint to the constrained bones.
		virtual void apply(Skeleton &skeleton, Physics physics) override;

		virtual bool isSourceActive() override;

		/// The bones that will be modified by this transform constraint.
		Array<Bone *> &getBones();

		/// The bone whose world transform will be copied to the constrained bones, or NULL when the
		/// TransformConstraintData::getVertexSource() is used.
		Bone *getSource();
		void setSource(Bone *source);

		/// The slot of the TransformConstraintData::getVertexSource() vertex source, else NULL. Ignored when the data has no vertex
		/// source; with neither a source bone nor a vertex source slot the constraint does nothing (the reference runtime throws).
		Slot *getSourceSlot();
		void setSourceSlot(Slot *sourceSlot);

		/// When set, the source bone is read relative to this bone.
		Bone *getRelativeSource();
		void setRelativeSource(Bone *relativeSource);

		/// When set, the constrained bones are set relative to this bone.
		Bone *getRelativeTarget();
		void setRelativeTarget(Bone *relativeTarget);

	private:
		Array<Bone *> _bones;
		Bone *_source;
		Slot *_sourceSlot;
		Bone *_relativeSource, *_relativeTarget;
		Array<float> _values;
		BonePose _relativePose, _vertexPose;
		float _relativeOffsets[6], _vertexWorld[6];
	};
}

#endif /* Spine_TransformConstraint_h */
