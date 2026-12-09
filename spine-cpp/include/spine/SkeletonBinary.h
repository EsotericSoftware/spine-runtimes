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

#ifndef Spine_SkeletonBinary_h
#define Spine_SkeletonBinary_h

#include <spine/Inherit.h>
#include <spine/Array.h>
#include <spine/SkeletonLoader.h>
#include <spine/SpineString.h>
#include <spine/Color.h>
#include <spine/BoneTimeline.h>
#include <spine/SkeletonData.h>
#include <spine/RangeConstraintData.h>

namespace spine {
	class SkeletonData;

	class Atlas;

	class AttachmentLoader;

	class LinkedMesh;
	class LinkedShape;
	class Style;
	class VertexSource;
	class BoneData;

	class Skin;

	class Attachment;

	class VertexAttachment;

	class Animation;

	class Timeline;

	class CurveTimeline;

	class BlendPose;

	class BlendTimeline;

	class CurveTimeline1;

	class BoneTimeline2;

	class Sequence;

	class SP_API SkeletonBinary : public SkeletonLoader {
	public:
		static const int BONE_ROTATE = 0;
		static const int BONE_TRANSLATE = 1;
		static const int BONE_TRANSLATEX = 2;
		static const int BONE_TRANSLATEY = 3;
		static const int BONE_SCALE = 4;
		static const int BONE_SCALEX = 5;
		static const int BONE_SCALEY = 6;
		static const int BONE_SHEAR = 7;
		static const int BONE_SHEARX = 8;
		static const int BONE_SHEARY = 9;
		static const int BONE_INHERIT = 10;

		static const int SLOT_ATTACHMENT = 0;
		static const int SLOT_RGBA = 1;
		static const int SLOT_RGB = 2;
		static const int SLOT_RGBA2 = 3;
		static const int SLOT_RGB2 = 4;
		static const int SLOT_ALPHA = 5;
		static const int SLOT_BLEND = 6;

		static const int GROUP_RGBA = 0;
		static const int GROUP_RGB = 1;
		static const int GROUP_RGBA2 = 2;
		static const int GROUP_RGB2 = 3;
		static const int GROUP_ALPHA = 4;
		static const int GROUP_CLIP = 5;
		static const int GROUP_BLEND = 6;

		static const int CONSTRAINT_IK = 0;
		static const int CONSTRAINT_PATH = 1;
		static const int CONSTRAINT_TRANSFORM = 2;
		static const int CONSTRAINT_PHYSICS = 3;
		static const int CONSTRAINT_SLIDER = 4;
		static const int CONSTRAINT_RANGE = 5;

		static const int ATTACHMENT_DEFORM = 0;
		static const int ATTACHMENT_SEQUENCE = 1;
		static const int ATTACHMENT_STYLE = 2;
		static const int ATTACHMENT_SCISSOR = 3;

		static const int STYLE_VALUE = 0;
		static const int STYLE_COLOR = 1;
		static const int STYLE_BOOL = 2;
		static const int STYLE_ARRAY = 3;
		static const int STYLE_SEQUENCE = 4;
		static const int STYLE_SCALED = 8;

		static const int PATH_POSITION = 0;
		static const int PATH_SPACING = 1;
		static const int PATH_MIX = 2;

		static const int PHYSICS_INERTIA = 0;
		static const int PHYSICS_STRENGTH = 1;
		static const int PHYSICS_DAMPING = 2;
		static const int PHYSICS_MASS = 4;
		static const int PHYSICS_WIND = 5;
		static const int PHYSICS_GRAVITY = 6;
		static const int PHYSICS_MIX = 7;
		static const int PHYSICS_RESET = 8;

		static const int SLIDER_TIME = 0;
		static const int SLIDER_MIX = 1;

		static const int RANGE_MIX = 0;
		static const int RANGE_LIMITS = 1;

		static const int CURVE_LINEAR = 0;
		static const int CURVE_STEPPED = 1;
		static const int CURVE_BEZIER = 2;

		explicit SkeletonBinary(Atlas &atlas);

		explicit SkeletonBinary(AttachmentLoader &attachmentLoader, bool ownsLoader = false);

		~SkeletonBinary();

		SkeletonData *readSkeletonData(const unsigned char *binary, int length);

		SkeletonData *readSkeletonDataFile(const String &path);

		const String &getError() const {
			return _error;
		}

	private:
		struct DataInput : public SpineObject {
			const unsigned char *cursor;
			const unsigned char *end;
			SkeletonData *skeletonData;
			bool overflow;

			DataInput(SkeletonData *skeletonData, const unsigned char *data, size_t length)
				: cursor(data), end(data + length), skeletonData(skeletonData), overflow(false) {
			}

			inline int read() {
				return readUnsignedByte();
			}

			inline void skip(int bytes) {
				if (bytes < 0 || (size_t) bytes > (size_t) (end - cursor)) {
					overflow = true;
					cursor = end;
					return;
				}
				cursor += bytes;
			}

			inline signed char readByte() {
				return (signed char) readUnsignedByte();
			}

			inline unsigned char readUnsignedByte() {
				if (cursor >= end) {
					overflow = true;
					return 0;
				}
				return (unsigned char) *cursor++;
			}

			inline bool readBoolean() {
				return readByte() != 0;
			}

			inline int readInt() {
				int result = readUnsignedByte();
				result <<= 8;
				result |= readUnsignedByte();
				result <<= 8;
				result |= readUnsignedByte();
				result <<= 8;
				result |= readUnsignedByte();
				return result;
			}

			inline long long readLong() {
				unsigned long long result = (unsigned int) readInt();
				result <<= 32;
				result |= (unsigned int) readInt();
				return (long long) result;
			}

			inline float readFloat() {
				union {
					int intValue;
					float floatValue;
				} intToFloat;
				intToFloat.intValue = readInt();
				return intToFloat.floatValue;
			}

			inline void readColor(Color &color) {
				color.r = readUnsignedByte() / 255.0f;
				color.g = readUnsignedByte() / 255.0f;
				color.b = readUnsignedByte() / 255.0f;
				color.a = readUnsignedByte() / 255.0f;
			}

			inline int readInt(bool optimizePositive) {
				// Unsigned arithmetic: the 5th byte shifts into the sign bit, which is UB for int.
				unsigned int b = readUnsignedByte();
				unsigned int value = b & 0x7F;
				if (b & 0x80) {
					b = readUnsignedByte();
					value |= (b & 0x7F) << 7;
					if (b & 0x80) {
						b = readUnsignedByte();
						value |= (b & 0x7F) << 14;
						if (b & 0x80) {
							b = readUnsignedByte();
							value |= (b & 0x7F) << 21;
							if (b & 0x80) value |= (readUnsignedByte() & 0x7Fu) << 28;
						}
					}
				}
				if (!optimizePositive) value = (value >> 1) ^ (0u - (value & 1));
				return (int) value;
			}

			char *readString() {
				int length = readInt(true);
				char *string;
				if (length == 0) return NULL;
				if (length < 0 || (size_t) (length - 1) > (size_t) (end - cursor)) {
					overflow = true;
					cursor = end;
					return NULL;
				}
				string = SpineExtension::alloc<char>(length, __FILE__, __LINE__);
				memcpy(string, cursor, length - 1);
				cursor += length - 1;
				string[length - 1] = '\0';
				return string;
			}

			char *readStringRef() {
				int index = readInt(true);
				if (index == 0) return NULL;
				if (index < 0 || (size_t) index > skeletonData->_strings.size()) {
					overflow = true;
					return NULL;
				}
				return skeletonData->_strings[index - 1];
			}
		};

		Array<LinkedMesh *> _linkedMeshes;
		Array<LinkedShape *> _linkedShapes;
		String _error;

		void setError(const String &message, const String &value);

		bool failed() const {
			return _error.length() > 0;
		}

		bool readSkeletonData(DataInput &input, SkeletonData *skeletonData);

		Skin *readSkin(DataInput &input, SkeletonData &skeletonData, bool defaultSkin, bool nonessential);

		Attachment *readAttachment(DataInput &input, SkeletonData &skeletonData, Skin &skin, int slotIndex, const String &placeholder,
								   bool nonessential);

		Style *readStyle(DataInput &input);

		void readContours(DataInput &input, Array<int> &contours);

		Sequence *readSequence(DataInput &input, bool hasPathSuffix);

		void readVertices(DataInput &input, bool hasWeights, int &length, int &weighted, Array<float> &vertices, Array<int> &bones);

		void readFloatArray(DataInput &input, int n, float scale, Array<float> &array);

		void readUnsignedShortArray(DataInput &input, int n, Array<unsigned short> &array);

		Animation *readAnimation(DataInput &input, const String &name, SkeletonData &skeletonData, bool nonessential);

		bool readTimelines(DataInput &input, SkeletonData &skeletonData, Array<Timeline *> &timelines);

		void skipAttachmentTimeline(DataInput &input, int timelineType, int frameCount);

		void skipCurves(DataInput &input, int frameCount, int valueBytes, int bezierBytes);

		bool readBlend(DataInput &input, BlendPose &pose, int blend, const String &name);

		void readBlendTimeline(DataInput &input, Array<Timeline *> &timelines, BlendTimeline *timeline);

		void readColorTimeline(DataInput &input, Array<Timeline *> &timelines, CurveTimeline *timeline, int n);

		void readTimeline(DataInput &input, Array<Timeline *> &timelines, CurveTimeline *timeline, int n, float scale, int mapped = -1);

		void readTimeline(DataInput &input, Array<Timeline *> &timelines, CurveTimeline *timeline, Array<float> &scales);

		float rangeScale(RangeProperty property);

		VertexSource *readVertexSource(DataInput &input, SkeletonData &skeletonData);

		void invalidStyle(DataInput &input, const char *message, const String &name);

		static int readCount(DataInput &input);

		BoneData *readOptionalBone(DataInput &input, Array<BoneData *> &bones);

		Array<int> *readDrawOrder(DataInput &input, int slotCount);

		void setBezier(DataInput &input, CurveTimeline *timeline, int bezier, int frame, int value, float time1, float time2, float value1,
					   float value2, float scale);
	};
}// namespace spine

#endif /* Spine_SkeletonBinary_h */
