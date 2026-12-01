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

#ifndef Spine_SkeletonClipping_h
#define Spine_SkeletonClipping_h

#include <spine/Array.h>
#include <spine/Triangulator.h>

namespace spine {
	class Slot;
	class Skeleton;
	class ClippingAttachment;

	/// SkeletonClipping::visibility() results.
	enum ClippingVisibility {
		ClippingVisibility_Visible = 0,
		ClippingVisibility_Hidden,
		ClippingVisibility_Partial
	};

	/// Clips triangles to a clipping attachment's polygon, or to outside of it for inverse clipping.
	class SP_API SkeletonClipping : public SpineObject {
	public:
		SkeletonClipping();

		/// Starts clipping with the clipping attachment's world vertices, if clipping is not already active.
		/// @return The number of convex polygons the clip is decomposed into, 0 if clipping did not start. Unlike the reference
		/// runtime, which prepares the clip lazily on first use, this prepares (and for concave clips triangulates and decomposes)
		/// the clip immediately to return the count.
		size_t clipStart(Skeleton &skeleton, Slot &slot, ClippingAttachment *clip);

		/// Starts clipping with precomputed clip polygon world vertices, x,y pairs. The clip is prepared lazily. Named clipStart in
		/// the reference runtime: a distinct name keeps the C API's clip_start function name for the overload above.
		void clipStartVertices(ClippingAttachment *clip, float *vertices, int offset, int count);

		void clipEnd(Slot &slot);

		void clipEnd();

		bool isClipping();

		/// The active clipping attachment, or NULL.
		ClippingAttachment *getClipAttachment();

		/// Incremented each time clipping starts.
		int getVersion();

		/// Inverse set when clipping started.
		bool getInverse();

		/// The world space clip polygon, made convex for non-convex inverse clips.
		Array<float> &getPolygon();

		/// Triangulates getPolygon(), once per clip. The returned array is reused.
		Array<int> &triangulate();

		/// Classifies x,y vertices against the active clip by their bounds: visible when no triangle needs clipping, hidden when
		/// clipping removes them all, else partial. Requires isClipping().
		ClippingVisibility visibility(float *vertices, int offset, int vertexCount);

		/// Conservative maximum vertices the clipTriangles methods can output per source triangle for the active clip. Requires
		/// isClipping().
		int maxClippedVertices();

		/// Clips x,y positions into getClippedVertices() and getClippedTriangles(). Triangles are uint16: output over 65,536 vertices
		/// (maxClippedVertices() per triangle) wraps them.
		/// @return False when no triangle crossed or was hidden by the clip, so the source can be drawn unchanged.
		bool clipTriangles(float *vertices, unsigned short *triangles, size_t trianglesLength);

		/// Clips positions with the given stride and UVs into getClippedVertices(), getClippedUVs() and getClippedTriangles().
		/// Unclipped triangles are copied.
		/// @return False when no triangle crossed or was hidden by the clip, so the source can be drawn unchanged.
		bool clipTriangles(float *vertices, unsigned short *triangles, size_t trianglesLength, float *uvs, size_t stride);

		bool clipTriangles(Array<float> &vertices, Array<unsigned short> &triangles, Array<float> &uvs, size_t stride);

		Array<float> &getClippedVertices();

		Array<unsigned short> &getClippedTriangles();

		Array<float> &getClippedUVs();

	private:
		Triangulator _triangulator;
		Array<float> _clippingPolygon;
		Array<Array<float> *> _clippingPolygons;
		Array<float> _clipOutput;
		Array<float> _clippedVertices;
		Array<unsigned short> _clippedTriangles;
		Array<float> _clippedUVs;
		Array<float> _inverseVertices;
		Array<float> _scratch;
		ClippingAttachment *_clipAttachment;
		bool _inverse, _convex;
		bool _prepared, _single, _decomposed, _triangulated;
		Array<int> *_triangles;
		int _version, _maxClippedVertices;
		float _minX, _minY, _maxX, _maxY;

		void clipStart(ClippingAttachment *clip);

		void prepare();

		void prepareClip();

		/// For non-inverse clips. Visible uses clip()'s edge test, so skipping it is exact.
		ClippingVisibility triangleVisibility(float x1, float y1, float x2, float y2, float x3, float y3);

		/// Clips the input triangle against the convex, clockwise clipping area. If the triangle lies entirely within the clipping
		/// area, false is returned. The clipping area must duplicate the first vertex at the end of the vertices list.
		bool clip(float x1, float y1, float x2, float y2, float x3, float y3, Array<float> *polygon);

		void clipInverse(float x1, float y1, float x2, float y2, float x3, float y3, Array<float> *polygon);

		static bool makeClockwise(Array<float> &polygon);

		void makeConvex(Array<float> &polygon);

		static bool inside(Array<float> &polygon, float x, float y);
	};
}

#endif /* Spine_SkeletonClipping_h */
