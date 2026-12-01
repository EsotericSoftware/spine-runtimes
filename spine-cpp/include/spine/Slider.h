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

#ifndef Spine_Slider_h
#define Spine_Slider_h

#include <spine/Constraint.h>
#include <spine/SliderData.h>
#include <spine/BonePose.h>
#include <spine/SliderPose.h>

namespace spine {
	class Skeleton;
	class Bone;
	class Animation;
	class Slot;

	/// Applies an animation based on either the slider's SliderPose::getTime() or a bone's transform property.
	///
	/// See https://esotericsoftware.com/spine-sliders Sliders in the Spine User Guide.
	// Non-exported base class that inherits from the template
	class SliderBase : public ConstraintGeneric<Slider, SliderData, SliderPose> {
	public:
		SliderBase(SliderData &data) : ConstraintGeneric<Slider, SliderData, SliderPose>(data) {
		}
	};

	class SP_API Slider : public SliderBase {
		friend class Skeleton;
		friend class SliderTimeline;
		friend class SliderMixTimeline;

		RTTI_DECL

	public:
		Slider(SliderData &data, Skeleton &skeleton);

		virtual Slider &copy(Skeleton &skeleton) override;

		virtual void apply(Skeleton &skeleton, Physics physics) override;

		virtual bool isSourceActive() override;

		/// When set, the bone's transform property is used to set the slider's SliderPose::getTime().
		Bone *getBone();
		void setBone(Bone *bone);

		/// The slot of the SliderData::getVertexSource() vertex source, else NULL. Ignored when the data has no vertex source (the
		/// reference runtime throws when applying), then the bone is used.
		Slot *getSlot();
		void setSlot(Slot *slot);

		/// When set, the bone is read relative to this bone.
		Bone *getRelative();
		void setRelative(Bone *relative);

	private:
		Bone *_bone, *_relative;
		Slot *_slot;
		BonePose _relativePose, _vertexPose;
		float _vertexWorld[6];
		static float _offsets[6];
	};
}

#endif /* Spine_Slider_h */