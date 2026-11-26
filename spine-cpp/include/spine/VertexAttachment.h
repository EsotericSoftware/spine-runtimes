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

#ifndef Spine_VertexAttachment_h
#define Spine_VertexAttachment_h

#include <spine/Array.h>
#include <spine/Attachment.h>

namespace spine {
	class Bone;
	class Skeleton;
	class Slot;

	/// Base class for an attachment with vertices that are transformed by one or more bones and can be deformed by
	/// SlotPose::getDeform().
	class SP_API VertexAttachment : public Attachment {
		friend class SkeletonBinary;
		friend class SkeletonJson;
		friend class DeformTimeline;

		RTTI_DECL

	public:
		explicit VertexAttachment(const String &name);
		virtual ~VertexAttachment();

		/// Transforms all local vertices to world coordinates, writing x,y pairs.
		void computeWorldVertices(Skeleton &skeleton, Slot &slot, float *worldVertices, int offset);
		void computeWorldVertices(Skeleton &skeleton, Slot &slot, Array<float> &worldVertices, int offset);

		/// Transforms a range of world vertex values to world coordinates, writing tightly packed x,y pairs.
		virtual void computeWorldVertices(Skeleton &skeleton, Slot &slot, int start, int count, float *worldVertices, int offset);
		void computeWorldVertices(Skeleton &skeleton, Slot &slot, int start, int count, Array<float> &worldVertices, int offset);

		/// Uses the specified bones for weighted vertices. Unweighted vertices always use the slot's bone.
		void computeWorldVertices(Array<Bone *> &skeletonBones, Slot &slot, int start, int count, float *worldVertices, int offset);

		/// Transforms weighted vertices from precomputed bones and vertices offsets, without deform.
		void computeWeightedVertices(Array<Bone *> &skeletonBones, int bonesOffset, int verticesOffset, int count, float *worldVertices, int offset);

		/// Compatibility overload for the pre-5.0 strided API.
		virtual void computeWorldVertices(Skeleton &skeleton, Slot &slot, size_t start, size_t count, float *worldVertices, size_t offset,
										  size_t stride);
		void computeWorldVertices(Skeleton &skeleton, Slot &slot, size_t start, size_t count, Array<float> &worldVertices, size_t offset,
								  size_t stride);

		/// The bones that affect weighted vertices. Empty when getWeightedVertexCount() is zero.
		Array<int> &getBones();
		virtual void setBones(Array<int> &bones);

		/// First getUnweightedVertexCount() values are x,y pairs. Remaining values are x,y,weight influence triplets.
		Array<float> &getVertices();
		void setVertices(Array<float> &vertices);

		size_t getWorldVerticesLength();
		void setWorldVerticesLength(size_t value);

		size_t getWeightedVertexCount();
		void setWeightedVertexCount(size_t value);

		size_t getUnweightedVertexCount();

		/// The number of deform values required by this attachment.
		size_t getDeformLength();

		void copyTo(VertexAttachment &other);

	protected:
		Array<int> _bones;
		Array<float> _vertices;
		size_t _worldVerticesLength;
		size_t _weightedVertexCount;
		int _fixedInfluence;

	private:
		void unweighted(Slot &slot, Array<float> &deform, float *worldVertices, int w, int v, int n);
		void fixed1(Array<Bone *> &skeletonBones, float *worldVertices, int w, int end, int v, int b);
		void fixedDeform1(Array<Bone *> &skeletonBones, Array<float> &deform, float *worldVertices, int w, int end, int v, int b, int f);
		void fixed2(Array<Bone *> &skeletonBones, float *worldVertices, int w, int end, int v, int b);
		void fixedDeform2(Array<Bone *> &skeletonBones, Array<float> &deform, float *worldVertices, int w, int end, int v, int b, int f);
		void varied(Array<Bone *> &skeletonBones, float *worldVertices, int w, int end, int v, int b);
		void variedDeform(Array<Bone *> &skeletonBones, Array<float> &deform, float *worldVertices, int w, int end, int v, int b, int f);
		int influencesBefore(int vertex);
	};
}

#endif /* Spine_VertexAttachment_h */
