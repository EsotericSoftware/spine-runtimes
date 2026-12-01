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

#ifndef Spine_Constraint_h
#define Spine_Constraint_h

#include <spine/Posed.h>
#include <spine/PosedActive.h>
#include <spine/Physics.h>
#include <spine/RTTI.h>
#include <spine/ConstraintData.h>

namespace spine {
	class Skeleton;

	class SP_API Constraint : public SpineObject {
		friend class Skeleton;

	public:
		RTTI_DECL_NOPARENT

		Constraint();
		virtual ~Constraint();

		virtual ConstraintData &getData() = 0;

		/// Applies the constraint.
		/// @param physics Determines how physics and other non-deterministic updates are applied.
		virtual void apply(Skeleton &skeleton, Physics physics) = 0;

		/// Returns false when a bone or slot the constraint reads is inactive, in which case the constraint isn't applied.
		virtual bool isSourceActive() = 0;

		/// Returns false when this constraint won't be updated by Skeleton::updateWorldTransform(Physics) because a skin is
		/// required and the active skin does not contain this item.
		virtual bool isActive() = 0;

		/// Sets the unconstrained pose to the setup pose.
		virtual void setupPose() = 0;

		/// Returns a copy of this constraint for the specified skeleton, which must be a copy of this constraint's skeleton.
		virtual Constraint &copy(Skeleton &skeleton) = 0;

	protected:
		virtual void setActive(bool active) = 0;
	};

	template<class T, class D, class P>
	class ConstraintGeneric : public PosedGeneric<D, P, P>, public PosedActive, public Constraint {
	public:
		ConstraintGeneric(D &data) : PosedGeneric<D, P, P>(data), PosedActive(), Constraint() {
		}

		virtual ~ConstraintGeneric() {
		}

		virtual D &getData() override {
			return PosedGeneric<D, P, P>::getData();
		}

		virtual bool isActive() override {
			return PosedActive::isActive();
		}

		virtual void setupPose() override {
			PosedGeneric<D, P, P>::setupPose();
		}

	protected:
		virtual void setActive(bool active) override {
			PosedActive::setActive(active);
		}
	};
}// namespace spine

#endif /* Spine_Constraint_h */
