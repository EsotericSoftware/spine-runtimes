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

#ifndef Spine_VertexSource_h
#define Spine_VertexSource_h

#include <spine/Array.h>
#include <spine/SpineObject.h>

namespace spine {
	class Attachment;
	class BonePose;
	class Skeleton;
	class Slot;
	class SlotData;
	class VertexAttachment;

	/// Provides a world transform from 3 vertices of a slot's attachment, for constraints that read a transform from vertices
	/// instead of a bone.
	class SP_API VertexSource : public SpineObject {
		friend class SkeletonJson;
		friend class SkeletonBinary;

	public:
		VertexSource(SlotData &slot, VertexAttachment &attachment);
		virtual ~VertexSource();

		/// Sets out's world transform from the vertices, validating the bones that are read: the slot bone and the vertices' bones.
		/// @param world Scratch for the 3 world vertices, length >= 6.
		/// @return False if the slot's applied attachment doesn't match (see matches()), else true.
		bool worldTransform(Skeleton &skeleton, Slot &slot, BonePose &out, float *world);

		/// Returns true if the attachment is the getAttachment() attachment or a linked mesh or shape of it.
		bool matches(Attachment *attachment);

		/// Computes derived data. Call after changing the attachment, the getVertices() vertices, or the attachment's vertices.
		void update();

		/// The slot whose attachment provides the vertices.
		SlotData &getSlot();

		/// The attachment providing the vertices. Linked meshes and shapes of it also provide them. Call update() after changing.
		VertexAttachment &getAttachment();
		void setAttachment(VertexAttachment &attachment);

		/// The indices of the 3 vertices. Call update() after changing.
		Array<int> &getVertices();

		/// The weight of the first vertex for the position.
		float getWeight1();

		/// The weight of the second vertex for the position. The third vertex has the remaining weight.
		float getWeight2();

		void setWeights(float weight1, float weight2);

		/// The edges from the first vertex to the second and third that give the slot bone's transform, in its coordinate system:
		/// x1,y1,x2,y2.
		Array<float> &getReference();
		void setReference(float x1, float y1, float x2, float y2);

	protected:
		/// Returns the deform for the vertices, empty for none.
		virtual Array<float> &deform(Slot &slot, VertexAttachment &attachment);

	private:
		void vertex(Skeleton &skeleton, VertexAttachment &attachment, BonePose &slotBone, Array<float> &deform, int i, float *world);

		SlotData &_slot;
		VertexAttachment *_attachment;
		Array<int> _vertices;
		float _weight1, _weight2;
		Array<float> _reference;
		float _ia, _ib, _ic, _id;
		int _offsets[9];
	};
}

#endif /* Spine_VertexSource_h */
