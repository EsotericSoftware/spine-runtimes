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

#ifndef SPINE_BONEPOSE_H_
#define SPINE_BONEPOSE_H_

#include <spine/BoneLocal.h>
#include <spine/RTTI.h>
#include <spine/Array.h>

namespace spine {
	class Bone;
	class Skeleton;

	/// The applied local pose and world transform for a bone. This is the bone's unconstrained pose with constraints applied and
	/// the world transform computed by Skeleton::updateWorldTransform(Physics) and updateWorldTransform(Skeleton).
	///
	/// If the world transform is changed, call updateLocalTransform(Skeleton) before using the local transform. The local
	/// transform may be needed by other code (eg to apply another constraint).
	///
	/// After changing the world transform, call updateWorldTransform(Skeleton) on every descendant bone. It may be more
	/// convenient to modify the local transform instead, then call Skeleton::updateWorldTransform(Physics) to update the world
	/// transforms for all bones and apply constraints.
	class SP_API BonePose : public BoneLocal {
		friend class IkConstraint;
		friend class PathConstraint;
		friend class PhysicsConstraint;
		friend class TransformConstraint;
		friend class TransformConstraintData;
		friend class FromRotate;
		friend class ToRotate;
		friend class FromX;
		friend class ToX;
		friend class FromY;
		friend class ToY;
		friend class FromScaleX;
		friend class ToScaleX;
		friend class FromScaleY;
		friend class ToScaleY;
		friend class FromShearX;
		friend class ToShearX;
		friend class FromShearY;
		friend class ToShearY;
		friend class Skeleton;
		friend class Bone;
		friend class Slider;
		friend class RangeConstraint;
		friend class VertexSource;
		friend class FromDistance;
		friend class ToDistance;
		friend class FromDirection;
		friend class ToDirection;

	public:
		BonePose();
		virtual ~BonePose();

		/// Called by Skeleton::updateCache() to compute the world transform, if needed.
		/// Computes the world transform if it is not current, first computing parent world transforms as needed. Must be called on
		/// the applied pose before reading world values during Skeleton::updateWorldTransform(Physics), eg by constraints.
		void validateWorldTransform(Skeleton &skeleton);

		/// Computes the world transform using the parent bone's world transform and this applied local pose. Child bones are not
		/// updated.
		///
		/// See <a href="https://esotericsoftware.com/spine-runtime-skeletons#World-transforms">World transforms</a> in the Spine
		/// Runtimes Guide.
		void updateWorldTransform(Skeleton &skeleton);

		/// Computes the local transform values from the world transform.
		///
		/// Some information is ambiguous in the world transform, such as -1,-1 scale versus 180 rotation. The local transform after
		/// calling this method is equivalent to the local transform used to compute the world transform, but may not be identical.
		void updateLocalTransform(Skeleton &skeleton);

		/// If the world transform has been modified by constraints and the local transform no longer matches,
		/// updateLocalTransform() is called. Call this after Skeleton::updateWorldTransform(Physics) before using the applied
		/// local transform.
		void validateLocalTransform(Skeleton &skeleton);

		/// Validates the local transform and marks the world transform of this bone and its descendants as not current. Must be
		/// called on the applied pose before modifying local values during Skeleton::updateWorldTransform(Physics).
		void modifyLocal(Skeleton &skeleton);

		/// Validates the parent world transform, marks the local transform stale and the world transforms of descendants as not
		/// current. Must be called on the applied pose before modifying world values during Skeleton::updateWorldTransform(Physics).
		void modifyWorld(Skeleton &skeleton);

		/// modifyWorld(Skeleton&) for bones that may be descendants of each other, so a bone's new world transform isn't reset by
		/// an ancestor's. Call validateParents() after the world values were written.
		static void modifyWorld(Skeleton &skeleton, Array<Bone *> &bones, size_t count);

		/// Computes stale bones between bones whose world values were written after modifyWorld(Skeleton&, Array<Bone*>&, size_t).
		static void validateParents(Skeleton &skeleton, Array<Bone *> &bones, size_t count);

		/// The world transform <code>[a b][c d]</code> x-axis x component.
		float getA();
		void setA(float a);

		/// The world transform <code>[a b][c d]</code> y-axis x component.
		float getB();
		void setB(float b);

		/// The world transform <code>[a b][c d]</code> x-axis y component.
		float getC();
		void setC(float c);

		/// The world transform <code>[a b][c d]</code> y-axis y component.
		float getD();
		void setD(float d);

		/// The world X position.
		float getWorldX();
		void setWorldX(float worldX);

		/// The world Y position.
		float getWorldY();
		void setWorldY(float worldY);

		/// The world rotation for the X axis, calculated using a and c. This is the direction the bone is pointing.
		float getWorldRotationX();

		/// The world rotation for the Y axis, calculated using b and d.
		float getWorldRotationY();

		/// The magnitude (always positive) of the world scale X, calculated using a and c.
		float getWorldScaleX();

		/// The magnitude (always positive) of the world scale Y, calculated using b and d.
		float getWorldScaleY();

		/// Transforms a point from world coordinates to the bone's local coordinates.
		void worldToLocal(float worldX, float worldY, float &outLocalX, float &outLocalY);

		/// Transforms a point from the bone's local coordinates to world coordinates.
		void localToWorld(float localX, float localY, float &outWorldX, float &outWorldY);

		/// Transforms a point from world coordinates to the parent bone's local coordinates.
		void worldToParent(float worldX, float worldY, float &outParentX, float &outParentY);

		/// Transforms a point from the parent bone's coordinates to world coordinates.
		void parentToWorld(float parentX, float parentY, float &outWorldX, float &outWorldY);

		/// Transforms a world rotation to a local rotation.
		float worldToLocalRotation(float worldRotation);

		/// Transforms a local rotation to a world rotation.
		float localToWorldRotation(float localRotation);

		/// Rotates the world transform the specified amount.
		void rotateWorld(float degrees);

	private:
		void setLocal(float ra, float rb, float rc, float rd);
		void setLocal(float ra, float rb, float rc, float rd, float ro);
		void resetWorld(Skeleton &skeleton, int update);
		void validateParent(Skeleton &skeleton);

	protected:
		Bone *_bone;
		float _a, _b, _worldX;
		float _c, _d, _worldY;
		int _world, _localStale;
	};
}// namespace spine

#endif /* SPINE_BONEPOSE_H_ */