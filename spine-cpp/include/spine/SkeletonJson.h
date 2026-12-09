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

#ifndef Spine_SkeletonJson_h
#define Spine_SkeletonJson_h

#include <spine/Array.h>
#include <spine/SkeletonLoader.h>
#include <spine/SpineString.h>

namespace spine {
	class Timeline;
	class CurveTimeline;
	class BlendPose;
	class BlendTimeline;
	class CurveTimeline1;
	class StyleArrayTimeline;
	class VertexAttachment;
	class VertexSource;
	class Json;
	class SkeletonData;
	class Atlas;
	class AttachmentLoader;
	class LinkedMesh;
	class LinkedShape;
	class Sequence;
	class Skin;
	class Attachment;
	class ShapeAttachment;
	class Style;
	class BoneData;
	class FromProperty;

	/// Loads skeleton data in the Spine JSON format.
	///
	/// JSON is human readable but the binary format is much smaller on disk and faster to load. See SkeletonBinary.
	///
	/// See [Spine JSON format](https://esotericsoftware.com/spine-json-format) and
	/// [JSON and binary data](https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the Spine
	/// Runtimes Guide.
	class SP_API SkeletonJson : public SkeletonLoader {
	public:
		explicit SkeletonJson(Atlas &atlas);

		explicit SkeletonJson(AttachmentLoader &attachmentLoader, bool ownsLoader = false);

		~SkeletonJson();

		/// Returns NULL on failure, see getError().
		SkeletonData *readSkeletonDataFile(const String &path);

		/// Returns NULL on failure, see getError().
		SkeletonData *readSkeletonData(const char *json);

		const String &getError() const {
			return _error;
		}

	private:
		Array<LinkedMesh *> _linkedMeshes;
		Array<LinkedShape *> _linkedShapes;
		String _error;

		bool readSkeletonData(Json *root, SkeletonData *skeletonData);

		FromProperty *fromProperty(const char *type);

		VertexSource *readVertexSource(Json *map, SkeletonData *skeletonData);

		bool bone(SkeletonData *skeletonData, Json *constraintMap, const char *key, BoneData *&bone);

		Attachment *readAttachment(Json *map, Skin *skin, int slotIndex, const char *placeholder, SkeletonData *skeletonData);

		Style *readStyle(Json *map, SkeletonData *skeletonData);

		Sequence *readSequence(Json *map);

		bool readVertices(Json *map, VertexAttachment *attachment, int verticesLength, SkeletonData *skeletonData);

		bool readAnimation(Json *map, const char *name, SkeletonData *skeletonData);

		bool readTimelines(Json *map, SkeletonData *skeletonData, Array<Timeline *> &timelines);

		bool readStyleTimelines(Json *timelineMap, ShapeAttachment *shape, int slotIndex, Array<Timeline *> &timelines);

		bool readStyleArrayTimeline(Array<Timeline *> &timelines, Json *keyMap, StyleArrayTimeline *timeline, int scaled);

		bool readColorTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline *timeline, int n);

		bool readBlend(Json *map, BlendPose &pose);

		bool readBlendTimeline(Array<Timeline *> &timelines, Json *keyMap, BlendTimeline *timeline);

		void readTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline1 *timeline, float defaultValue, float scale);

		void readTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline *timeline, const float *defaults, float scale, int mapped,
						  const char **names, int n);

		void readTimeline(Array<Timeline *> &timelines, Json *keyMap, CurveTimeline *timeline, Array<String> &names, Array<float> &scales);

		bool readDrawOrder(SkeletonData *skeletonData, Json *keyMap, int slotCount, Array<int> *folderSlots, Array<int> *&drawOrder);

		static int readCurve(Json *curve, CurveTimeline *timeline, int bezier, int frame, int value, float time1, float time2, float value1,
							 float value2, float scale);

		static int readCurve(Json *curve, CurveTimeline *timeline, int bezier, int frame, int value, int index, float time1, float time2,
							 float value1, float value2, float scale);

		static void addTimelineSlot(Attachment *source, int slotIndex);

		int styleBlockIndex(ShapeAttachment *shape, int blockIndex, int count);

		int group(Style *style, int blockIndex, const char *name);

		void setError(const String &message, const String &value);

		bool failed() const {
			return _error.length() > 0;
		}
	};
}

#endif /* Spine_SkeletonJson_h */
