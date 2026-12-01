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

#include <spine/Sequence.h>
#include <spine/MathUtil.h>
#include <spine/MeshAttachment.h>
#include <spine/RegionAttachment.h>
#include <spine/SlotPose.h>

using namespace spine;

int Sequence::_nextID = 0;

Sequence::Sequence(int count, bool pathSuffix)
	: _id(nextID()), _regions(count), _pathSuffix(pathSuffix), _uvs(), _offsets(), _start(0), _digits(0), _setupIndex(0) {
	_regions.setSize(count, NULL);
}

Sequence::Sequence(const Sequence &other)
	: _id(nextID()), _regions(other._regions), _pathSuffix(other._pathSuffix), _uvs(other._uvs), _offsets(other._offsets), _start(other._start),
	  _digits(other._digits), _setupIndex(other._setupIndex) {
}

Sequence::~Sequence() {
}

int Sequence::indexAt(float time, SequenceMode mode, int index, float beforeTime, float delay) {
	if (mode == SequenceMode_hold) return index;
	int count = (int) _regions.size();
	if (count == 0) return index;
	// Like a Java (int) cast, which is defined for NaN and out of range values (eg a 0 delay), unlike C++. Kept far from the int
	// limits so the arithmetic below can't overflow.
	float frames = index + ((time - beforeTime) / delay + 0.0001f);
	index = frames != frames ? 0 : frames >= 1e9f ? 1000000000 : frames <= -1e9f ? -1000000000 : (int) frames;
	switch (mode) {
		case SequenceMode_once:
			index = MathUtil::min(count - 1, index);
			break;
		case SequenceMode_loop:
			index %= count;
			break;
		case SequenceMode_pingpong: {
			int n = (count << 1) - 2;
			index = n == 0 ? 0 : index % n;
			if (index >= count) index = n - index;
			break;
		}
		case SequenceMode_onceReverse:
			index = MathUtil::max(count - 1 - index, 0);
			break;
		case SequenceMode_loopReverse:
			index = count - 1 - (index % count);
			break;
		case SequenceMode_pingpongReverse: {
			int n = (count << 1) - 2;
			index = n == 0 ? 0 : (index + count - 1) % n;
			if (index >= count) index = n - index;
			break;
		}
		default:
			break;
	}
	// Only invalid data (eg a negative delay) gives an index out of range, which the reference runtime throws for.
	return index < 0 ? 0 : index >= count ? count - 1 : index;
}

void Sequence::update(RegionAttachment &attachment) {
	int regionCount = (int) _regions.size();
	Array<float> empty;
	_uvs.setSize(regionCount, empty);
	_offsets.setSize(regionCount, empty);
	for (int i = 0; i < regionCount; i++) {
		_uvs[i].setSize(8, 0);
		_offsets[i].setSize(8, 0);
		RegionAttachment::computeUVs(_regions[i], attachment.getX(), attachment.getY(), attachment.getScaleX(), attachment.getScaleY(),
									 attachment.getRotation(), attachment.getWidth(), attachment.getHeight(), _offsets[i], _uvs[i]);
	}
}

void Sequence::update(MeshAttachment &attachment) {
	int regionCount = (int) _regions.size();
	Array<float> empty;
	_uvs.setSize(regionCount, empty);
	_offsets.clear();
	for (int i = 0; i < regionCount; i++) {
		_uvs[i].setSize(attachment.getRegionUVs().size(), 0);
		MeshAttachment::computeUVs(_regions[i], attachment.getRegionUVs(), _uvs[i]);
	}
}

int Sequence::resolveIndex(SlotPose &pose) {
	int index = pose.getSequenceIndex();
	if (index == -1) index = _setupIndex;
	if (index >= (int) _regions.size()) index = (int) _regions.size() - 1;
	return index;
}

TextureRegion *Sequence::getRegion(int index) {
	return _regions[index];
}

Array<float> &Sequence::getUVs(int index) {
	return _uvs[index];
}

Array<float> &Sequence::getOffsets(int index) {
	return _offsets[index];
}

String &Sequence::getPath(const String &basePath, int index) {
	if (!_pathSuffix) {
		_tmpPath = basePath;
		return _tmpPath;
	}
	_tmpPath = basePath;
	String frame;
	frame.append(_start + index);
	for (int i = _digits - (int) frame.length(); i > 0; i--) _tmpPath.append("0");
	_tmpPath.append(frame);
	return _tmpPath;
}

int Sequence::nextID() {
	return _nextID++;
}
