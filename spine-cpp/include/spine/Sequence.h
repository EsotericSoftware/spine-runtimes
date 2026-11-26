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

#ifndef Spine_Sequence_h
#define Spine_Sequence_h

#include <spine/Array.h>
#include <spine/RTTI.h>
#include <spine/SpineString.h>
#include <spine/TextureRegion.h>

namespace spine {
	class SlotPose;
	class RegionAttachment;
	class MeshAttachment;

	class SkeletonBinary;
	class SkeletonJson;

	/// Holds texture regions, UVs, and vertex offsets for rendering a region or mesh attachment.
	/// Regions must be populated and update() called before use.
	enum SequenceMode {
		SequenceMode_hold = 0,
		SequenceMode_once = 1,
		SequenceMode_loop = 2,
		SequenceMode_pingpong = 3,
		SequenceMode_onceReverse = 4,
		SequenceMode_loopReverse = 5,
		SequenceMode_pingpongReverse = 6
	};

	class SP_API Sequence : public SpineObject {
		friend class SkeletonBinary;
		friend class SkeletonJson;

	public:
		/// @param count The number of texture regions this sequence will display.
		/// @param pathSuffix If true, getPath(String, int) has a numeric suffix. If false, all regions will use the same path,
		/// so count should be 1.
		Sequence(int count, bool pathSuffix);

		/// Copy constructor.
		Sequence(const Sequence &other);

		~Sequence();

		/// Computes UVs and offsets for the specified attachment. Must be called if the regions
		/// or attachment properties are changed.
		void update(RegionAttachment &attachment);
		void update(MeshAttachment &attachment);

		/// The list of texture regions this sequence will display.
		Array<TextureRegion *> &getRegions() {
			return _regions;
		}

		/// Returns the getRegions() index for SlotPose::getSequenceIndex().
		int resolveIndex(SlotPose &pose);

		/// Returns the regions index to display for the specified time and mode.
		/// @param index The index at beforeTime.
		/// @param beforeTime The time of the frame that set the index.
		/// @param delay The time between regions.
		int indexAt(float time, SequenceMode mode, int index, float beforeTime, float delay);

		/// Returns the texture region from getRegions() for the specified index.
		TextureRegion *getRegion(int index);

		/// Returns the UVs for the specified index. getRegions() must be populated and update() called before calling this method.
		Array<float> &getUVs(int index);

		/// Returns vertex offsets from the center of a RegionAttachment. Invalid to call for a MeshAttachment.
		Array<float> &getOffsets(int index);

		/// The starting number for the numeric getPath(String, int) suffix.
		int getStart() {
			return _start;
		}

		void setStart(int start) {
			_start = start;
		}

		/// The minimum number of digits in the numeric getPath(String, int) suffix, for zero padding. 0 for no zero padding.
		int getDigits() {
			return _digits;
		}

		void setDigits(int digits) {
			_digits = digits;
		}

		/// The index of the region to show for the setup pose.
		int getSetupIndex() {
			return _setupIndex;
		}

		void setSetupIndex(int setupIndex) {
			_setupIndex = setupIndex;
		}

		/// Returns true if getPath(String, int) has a numeric suffix.
		bool hasPathSuffix() {
			return _pathSuffix;
		}

		/// Returns the specified base path with an optional numeric suffix for the specified index.
		String &getPath(const String &basePath, int index);

		/// Returns a unique ID for this sequence.
		int getId() {
			return _id;
		}

	private:
		static int _nextID;
		int _id;
		Array<TextureRegion *> _regions;
		bool _pathSuffix;
		Array<Array<float>> _uvs;
		Array<Array<float>> _offsets;
		int _start;
		int _digits;
		int _setupIndex;
		String _tmpPath;

		static int nextID();
	};

	/// Controls how getRegions() are displayed over time.
	inline SequenceMode SequenceMode_valueOf(const String &value) {
		if (value == "hold") return SequenceMode_hold;
		if (value == "once") return SequenceMode_once;
		if (value == "loop") return SequenceMode_loop;
		if (value == "pingpong") return SequenceMode_pingpong;
		if (value == "onceReverse") return SequenceMode_onceReverse;
		if (value == "loopReverse") return SequenceMode_loopReverse;
		if (value == "pingpongReverse") return SequenceMode_pingpongReverse;
		return SequenceMode_hold;
	}
}

#endif
