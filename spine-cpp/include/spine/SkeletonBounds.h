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

#ifndef Spine_SkeletonBounds_h
#define Spine_SkeletonBounds_h

#include <spine/Array.h>
#include <spine/Pool.h>
#include <spine/SpineObject.h>

namespace spine {
	class Skeleton;

	class BoundingBoxAttachment;

	class Polygon;

	/// Collects each BoundingBoxAttachment that is visible and computes the world vertices for its polygon.
	/// The polygon vertices are provided along with convenience methods for doing hit detection.
	class SP_API SkeletonBounds : public SpineObject {
	public:
		SkeletonBounds();

		~SkeletonBounds();

		/// Clears any previous polygons, finds all visible bounding box attachments,
		/// and computes the world vertices for each bounding box's polygon.
		/// @param skeleton The skeleton.
		/// @param updateAabb
		/// If true, the axis aligned bounding box containing all the polygons is computed.
		/// If false, the SkeletonBounds AABB methods will always return true.
		///
		void update(Skeleton &skeleton, bool updateAabb);

		/// Returns true if the axis aligned bounding box contains the point.
		bool aabbContainsPoint(float x, float y);

		/// Returns true if the axis aligned bounding box intersects the line segment.
		bool aabbIntersectsSegment(float x1, float y1, float x2, float y2);

		/// Returns true if the axis aligned bounding box intersects the axis aligned bounding box of the specified bounds.
		bool aabbIntersectsSkeleton(SkeletonBounds &bounds);

		/// Returns true if the polygon contains the point.
		bool containsPoint(Polygon &polygon, float x, float y);

		/// Returns the first bounding box attachment that contains the point, or null. When doing many checks, it is usually more
		/// efficient to only call this method if aabbContainsPoint(float, float) returns true.
		BoundingBoxAttachment *containsPoint(float x, float y);

		/// Returns the first bounding box attachment that contains any part of the line segment, or null. When doing many checks, it
		/// is usually more efficient to only call this method if aabbIntersectsSegment(float, float, float, float) returns true.
		BoundingBoxAttachment *intersectsSegment(float x1, float y1, float x2, float y2);

		/// Returns true if the polygon contains any part of the line segment.
		bool intersectsSegment(Polygon &polygon, float x1, float y1, float x2, float y2);

		/// Returns the polygon for the given bounding box attachment or null if no
		/// polygon can be found for the attachment. Requires a call to update() first.
		Polygon *getPolygon(BoundingBoxAttachment *attachment);

		/// Returns the bounding box for the given polygon or null. Requires a call to update() first.
		BoundingBoxAttachment *getBoundingBox(Polygon *polygon);

		/// Returns all polygons or an empty array. Requires a call to update() first.
		Array<Polygon *> &getPolygons();

		/// Returns all bounding boxes. Requires a call to update() first.
		Array<BoundingBoxAttachment *> &getBoundingBoxes();

		/// The left edge of the axis aligned bounding box.
		float getMinX();

		/// The bottom edge of the axis aligned bounding box.
		float getMinY();

		/// The right edge of the axis aligned bounding box.
		float getMaxX();

		/// The top edge of the axis aligned bounding box.
		float getMaxY();

		/// The width of the axis aligned bounding box.
		float getWidth();

		/// The height of the axis aligned bounding box.
		float getHeight();

	private:
		Pool<Polygon> _polygonPool;
		Array<BoundingBoxAttachment *> _boundingBoxes;
		Array<Polygon *> _polygons;
		float _minX, _minY, _maxX, _maxY;

		void aabbCompute();
	};

	class Polygon : public SpineObject {
	public:
		Array<float> _vertices;
		int _count;

		Polygon() : _count(0) {
			_vertices.ensureCapacity(16);
		}
	};
}

#endif /* Spine_SkeletonBounds_h */
