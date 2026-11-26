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

#include <spine/PathAttachment.h>

using namespace spine;

RTTI_IMPL(PathAttachment, VertexAttachment)

PathAttachment::PathAttachment(const String &name) : VertexAttachment(name), _closed(false), _constantSpeed(false), _color(1, 0.5f, 0, 1) { // ff7f00ff
}

Array<float> &PathAttachment::getLengths() {
	return _lengths;
}

void PathAttachment::setLengths(Array<float> &inValue) {
	_lengths.clearAndAddAll(inValue);
}

bool PathAttachment::getClosed() {
	return _closed;
}

void PathAttachment::setClosed(bool inValue) {
	_closed = inValue;
}

bool PathAttachment::getConstantSpeed() {
	return _constantSpeed;
}

void PathAttachment::setConstantSpeed(bool inValue) {
	_constantSpeed = inValue;
}

void PathAttachment::setBones(Array<int> &bones) {
	VertexAttachment::setBones(bones);
	_influenceBones.clear();
	for (size_t i = 0, n = bones.size(); i < n;) {
		size_t nn = bones[i] + i + 1;
		for (i++; i < nn; i++) {
			int bone = bones[i];
			if (!_influenceBones.contains(bone)) _influenceBones.add(bone);
		}
	}
	// Sort ascending (insertion sort, the count is small).
	for (size_t i = 1, n = _influenceBones.size(); i < n; i++) {
		int value = _influenceBones[i];
		size_t ii = i;
		for (; ii > 0 && _influenceBones[ii - 1] > value; ii--) _influenceBones[ii] = _influenceBones[ii - 1];
		_influenceBones[ii] = value;
	}
}

Array<int> &PathAttachment::getInfluenceBones() {
	return _influenceBones;
}

Color &PathAttachment::getColor() {
	return _color;
}

Attachment &PathAttachment::copy() {
	PathAttachment *copy = new (__FILE__, __LINE__) PathAttachment(getName());
	copyTo(*copy);
	copy->_lengths.clearAndAddAll(_lengths);
	copy->_closed = _closed;
	copy->_constantSpeed = _constantSpeed;
	copy->_influenceBones.clearAndAddAll(_influenceBones);
	copy->_color.set(_color);
	return *copy;
}
