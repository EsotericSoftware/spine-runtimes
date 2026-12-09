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

#ifndef Spine_Skeleton_h
#define Spine_Skeleton_h

#include <spine/Array.h>
#include <spine/MathUtil.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>
#include <spine/Color.h>
#include <spine/Physics.h>
#include <spine/Posed.h>
#include <spine/Constraint.h>
#include <spine/DrawOrder.h>

namespace spine {
	class SkeletonData;

	class Bone;

	class BonePose;

	class Updatable;

	class Slot;

	class Group;

	class DrawOrder;

	class IkConstraint;

	class PathConstraint;

	class PhysicsConstraint;

	class TransformConstraint;

	class Skin;

	class Attachment;

	class SkeletonClipping;

	/// Stores bones and slots to be posed by animations and application code. Multiple skeleton instances can share the same
	/// SkeletonData, including animations, attachments, and skins.
	///
	/// After posing, call updateWorldTransform(Physics) to apply constraints and compute world transforms for rendering.
	class SP_API Skeleton : public SpineObject {
		friend class AnimationState;

		friend class SkeletonBounds;

		friend class SkeletonClipping;

		friend class SlotCurveTimeline;

		friend class AttachmentTimeline;

		friend class RGBATimeline;

		friend class RGBTimeline;

		friend class AlphaTimeline;

		friend class RGBA2Timeline;

		friend class RGB2Timeline;

		friend class DeformTimeline;

		friend class DrawOrderFolderTimeline;

		friend class DrawOrderTimeline;

		friend class EventTimeline;

		friend class IkConstraintTimeline;

		friend class InheritTimeline;

		friend class PathConstraint;

		friend class PathConstraintMixTimeline;

		friend class PathConstraintPositionTimeline;

		friend class PathConstraintSpacingTimeline;

		friend class SliderTimeline;

		friend class SliderMixTimeline;

		friend class ScaleTimeline;

		friend class ScaleXTimeline;

		friend class ScaleYTimeline;

		friend class ShearTimeline;

		friend class ShearXTimeline;

		friend class ShearYTimeline;

		friend class TransformConstraintTimeline;

		friend class BoneTimeline1;

		friend class BoneTimeline2;

		friend class RotateTimeline;

		friend class TranslateTimeline;

		friend class TranslateXTimeline;

		friend class TranslateYTimeline;

		friend class TwoColorTimeline;

		friend class PhysicsConstraint;

		friend class Bone;

		friend class BonePose;

		friend class IkConstraint;

		friend class PathConstraint;

		friend class PhysicsConstraint;

		friend class TransformConstraint;

		friend class Slider;

	public:
		explicit Skeleton(SkeletonData &skeletonData);

		/// Copies the skeleton's bones, groups, slots, draw order and constraints with their current poses, and its skin, color,
		/// position, scale, time, wind and gravity.
		Skeleton(Skeleton &skeleton);

		~Skeleton();

		/// Caches information about bones and constraints. Must be called if the active skin is modified or if bones, constraints, or
		/// weighted path attachments are added or removed.
		/// Determines which bones and constraints are active. Must be called if the skin is modified or if bones or constraints
		/// are added or removed. Deferred until the next updateWorldTransform() when called while constraints are applied.
		void updateActive();

		/// Updates the world transform for each bone and applies all constraints.
		///
		/// See [World transforms](http://esotericsoftware.com/spine-runtime-skeletons#World-transforms) in the Spine
		/// Runtimes Guide.
		void updateWorldTransform(Physics physics);


		/// Sets the bones, constraints, and slots to their setup pose values.
		void setupPose();

		/// Sets the bones and constraints to their setup pose values.
		void setupPoseBones();

		void setupPoseSlots();

		/// Sets the groups to their setup pose values.
		void setupPoseGroups();

		/// The skeleton's groups.
		Array<Group *> &getGroups();

		/// Finds a group by comparing each group's name. It is more efficient to cache the results of this method than to call it
		/// multiple times.
		/// @return May be NULL.
		Group *findGroup(const String &groupName);

		SkeletonData &getData();

		Array<Bone *> &getBones();

		Bone *getRootBone();

		/// @return May be NULL.
		Bone *findBone(const String &boneName);

		/// The skeleton's slots in setup pose order. To change the order use DrawOrder::getPose(). For rendering use
		/// DrawOrder::getAppliedPose().
		Array<Slot *> &getSlots();

		/// @return May be NULL.
		Slot *findSlot(const String &slotName);

		/// The skeleton's draw order. Use DrawOrder::getAppliedPose() for rendering and DrawOrder::getPose() for changing the
		/// draw order.
		DrawOrder &getDrawOrder();

		Skin *getSkin();

		/// Sets a skin by name (see setSkin).
		void setSkin(const String &skinName);

		/// Sets the skin used to look up attachments before looking in SkeletonData::getDefaultSkin(). If the skin is changed,
		/// updateCache() is called.
		///
		/// Attachments from the new skin are attached if the corresponding attachment from the old skin was attached. If there was
		/// no old skin, each slot's setup pose placeholder attachment is attached from the new skin.
		///
		/// After changing the skin, the visible attachments can be reset to those attached in the setup pose by calling
		/// setupPoseSlots(). Also, AnimationState::apply(Skeleton&) is often called before the next time the skeleton is rendered
		/// so attachment keys in the current animation(s) can hide or show attachments from the new skin.
		/// @param newSkin May be NULL.
		void setSkin(Skin *newSkin);

		/// Finds an attachment by looking in getSkin() and SkeletonData::getDefaultSkin() using the slot name and skin
		/// placeholder name. First the skin is checked and if the attachment was not found, the default skin is checked.
		/// @return May be NULL.
		Attachment *getAttachment(const String &slotName, const String &placeholder);

		/// Finds an attachment by looking in getSkin() and SkeletonData::getDefaultSkin() using the slot index and skin
		/// placeholder name. First the skin is checked and if the attachment was not found, the default skin is checked.
		/// @return May be NULL.
		Attachment *getAttachment(int slotIndex, const String &placeholder);

		/// A convenience method to set an attachment by finding the slot with findSlot(String), finding the attachment with
		/// getAttachment(int, String), then setting the slot's SlotPose::getAttachment().
		/// @param placeholder May be empty.
		void setAttachment(const String &slotName, const String &placeholder);

		Array<Constraint *> &getConstraints();

		/// The skeleton's physics constraints.
		Array<PhysicsConstraint *> &getPhysicsConstraints();

		/// Finds a constraint of the specified type by comparing each constraint's name. It is more efficient to cache the results of
		/// this method than to call it multiple times.
		template<class T>
		T *findConstraint(const String &constraintName) {
			if (constraintName.isEmpty()) return NULL;
			for (size_t i = 0; i < _constraints.size(); i++) {
				Constraint *constraint = _constraints[i];
				if (constraint->getRTTI().instanceOf(T::rtti)) {
					if (constraint->getData().getName() == constraintName) {
						return (T *) constraint;
					}
				}
			}
			return NULL;
		}

		/// Returns the axis aligned bounding box (AABB) of the region and mesh attachments for the applied pose.
		/// @param outX The horizontal distance between the skeleton origin and the left side of the AABB.
		/// @param outY The vertical distance between the skeleton origin and the bottom side of the AABB.
		/// @param outWidth The width of the AABB
		/// @param outHeight The height of the AABB.
		/// @return False if nothing was bounded (see the overload below).
		bool getBounds(float &outX, float &outY, float &outWidth, float &outHeight);

		/// Returns the axis aligned bounding box (AABB) of the region, mesh, and shape attachments for the applied pose, except those
		/// that are hidden (Slot::isHidden()). When nothing is bounded, like the reference runtime the result starts from the int limits:
		/// x and y are 2147483648 and width and height -4294967296.
		/// @param outX The horizontal distance between the skeleton origin and the left side of the AABB.
		/// @param outY The vertical distance between the skeleton origin and the bottom side of the AABB.
		/// @param outWidth The width of the AABB
		/// @param outHeight The height of the AABB.
		/// @param outVertexBuffer Reference to hold an array of floats. This method will assign it with new floats as needed.
		/// @param clipping Pointer to a SkeletonClipping instance or NULL. If a clipper is given, clipping attachments will be taken into account.
		/// @return False if nothing was bounded, in which case the outputs are the int limits described above. The reference runtime
		/// has no return value: compare the size to 0 there.
		bool getBounds(float &outX, float &outY, float &outWidth, float &outHeight, Array<float> &outVertexBuffer, SkeletonClipping *clipping);

		Color &getColor();

		void setColor(Color &color);

		void setColor(float r, float g, float b, float a);

		float getScaleX();

		void setScaleX(float inValue);

		float getScaleY();

		void setScaleY(float inValue);

		void setScale(float scaleX, float scaleY);

		float getX();

		void setX(float inValue);

		float getY();

		void setY(float inValue);

		void setPosition(float x, float y);

		void getPosition(float &x, float &y);

		/// The x component of a vector that defines the direction PhysicsConstraintPose::getWind() is applied.
		float getWindX();

		void setWindX(float windX);

		/// The y component of a vector that defines the direction PhysicsConstraintPose::getWind() is applied.
		float getWindY();

		void setWindY(float windY);

		/// The x component of a vector that defines the direction PhysicsConstraintPose::getGravity() is applied.
		float getGravityX();

		void setGravityX(float gravityX);

		/// The y component of a vector that defines the direction PhysicsConstraintPose::getGravity() is applied.
		float getGravityY();

		void setGravityY(float gravityY);

		/// Rotates the physics constraint so next {@link #update(Physics)} forces are applied as if the bone rotated around the
		/// specified point in world space.
		void physicsTranslate(float x, float y);

		/// Calls {@link PhysicsConstraint#rotate(float, float, float)} for each physics constraint. */
		void physicsRotate(float x, float y, float degrees);

		/// Returns the skeleton's time, used for time-based manipulations, such as PhysicsConstraint.
		///
		/// See update().
		float getTime();

		void setTime(float time);

		void update(float delta);

	protected:
		SkeletonData &_data;
		Array<Bone *> _bones;
		Array<Group *> _groups;
		Array<Slot *> _slots;
		DrawOrder _drawOrder;
		Array<Constraint *> _constraints;
		Array<PhysicsConstraint *> _physics;
		Array<Bone *> _activeBones;
		Array<Constraint *> _activeConstraints;
		Array<Posed *> _constrained;
		Skin *_skin;
		Color _color;
		float _x, _y;
		float _scaleX, _scaleY;
		float _windX, _windY, _gravityX, _gravityY;
		float _time;
		int _update;
		bool _applying, _activeChanged, _skinChanged;
		Skin *_newSkin;

		friend void addConstrainedPosed(Skeleton &skeleton, Posed &object);
	};
}// namespace spine

#endif /* Spine_Skeleton_h */
