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

#ifndef Spine_PathConstraintPose_h
#define Spine_PathConstraintPose_h

#include <spine/Pose.h>
#include <spine/RTTI.h>

namespace spine {
	/// Stores a pose for a path constraint.
	class SP_API PathConstraintPose : public Pose<PathConstraintPose> {
		friend class PathConstraint;
		friend class PathConstraintPositionTimeline;
		friend class PathConstraintSpacingTimeline;
		friend class PathConstraintMixTimeline;
		friend class SkeletonJson;
		friend class SkeletonBinary;

	private:
		float _position;
		float _spacing;
		float _mixRotate;
		float _mixX;
		float _mixY;

	public:
		PathConstraintPose();
		virtual ~PathConstraintPose();

		virtual void set(PathConstraintPose &pose) override;

		/// The position along the path.
		float getPosition();
		void setPosition(float position);

		/// The spacing between bones.
		float getSpacing();
		void setSpacing(float spacing);

		/// A percentage (0-1) that controls the mix between the constrained and unconstrained rotation.
		float getMixRotate();
		void setMixRotate(float mixRotate);

		/// A percentage (0-1) that controls the mix between the constrained and unconstrained translation X.
		float getMixX();
		void setMixX(float mixX);

		/// A percentage (0-1) that controls the mix between the constrained and unconstrained translation Y.
		float getMixY();
		void setMixY(float mixY);
	};
}

#endif