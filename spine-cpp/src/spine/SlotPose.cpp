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

#include <spine/SlotPose.h>
#include <spine/Attachment.h>
#include <spine/VertexAttachment.h>

using namespace spine;

SlotPose::SlotPose()
	: _color(1, 1, 1, 1), _darkColor(0, 0, 0, 0), _hasDarkColor(false), _attachment(nullptr), _sequenceIndex(0), _deform(&_deformOwned),
	  _block(NULL) {
}

SlotPose::~SlotPose() {
}

void SlotPose::set(SlotPose &pose) {
	set(pose, true);

	Array<float> *poseBlock = pose._block;
	if (poseBlock != NULL && poseBlock == &pose._blockOwned) {
		size_t n = poseBlock->size();
		if (_blockOwned.size() < n) _blockOwned.setSize(n, 0);
		for (size_t i = 0; i < n; i++) _blockOwned[i] = (*poseBlock)[i];
		_block = &_blockOwned;
	}
}

void SlotPose::set(SlotPose &pose, bool copyDeform) {
	_color.set(pose._color);
	if (_hasDarkColor) _darkColor.set(pose._darkColor);
	_attachment = pose._attachment;
	_sequenceIndex = pose._sequenceIndex;
	setBlend(pose);

	if (copyDeform) {
		_deform = &_deformOwned;
		_deformOwned.clearAndAddAll(*pose._deform);
	} else
		_deform = pose._deform;

	_block = pose._block;
}

Color &SlotPose::getColor() {
	return _color;
}

Color &SlotPose::getDarkColor() {
	return _darkColor;
}

bool SlotPose::hasDarkColor() {
	return _hasDarkColor;
}

void SlotPose::setHasDarkColor(bool hasDarkColor) {
	_hasDarkColor = hasDarkColor;
}

Attachment *SlotPose::getAttachment() {
	return _attachment;
}

void SlotPose::setAttachment(Attachment *attachment) {
	if (_attachment == attachment) return;
	if (!attachment || !attachment->getRTTI().instanceOf(VertexAttachment::rtti) || !_attachment ||
		!_attachment->getRTTI().instanceOf(VertexAttachment::rtti) || attachment->getTimelineAttachment() != _attachment->getTimelineAttachment()) {
		_deform = &_deformOwned;
		_deformOwned.clear();
	}
	_block = attachment != NULL && attachment->hasSetupBlock() ? &attachment->getSetupBlock() : NULL;
	_attachment = attachment;
	_sequenceIndex = -1;
}

int SlotPose::getSequenceIndex() {
	return _sequenceIndex;
}

void SlotPose::setSequenceIndex(int sequenceIndex) {
	_sequenceIndex = sequenceIndex;
}

Array<float> &SlotPose::getDeform() {
	return *_deform;
}

Array<float> &SlotPose::writableDeform(bool copy) {
	if (_deform != &_deformOwned) {
		if (copy) _deformOwned.clearAndAddAll(*_deform);
		_deform = &_deformOwned;
	}
	return _deformOwned;
}

Array<float> &SlotPose::getBlock() {
	return _block != NULL ? *_block : _noBlock;
}

bool SlotPose::hasBlock() {
	return _block != NULL;
}

void SlotPose::setBlockValue(int blockIndex, float value) {
	writableBlock()[blockIndex] = value;
}

Array<float> &SlotPose::writableBlock() {
	Array<float> *block = _block;
	if (block != &_blockOwned) {
		size_t n = block->size();
		if (_blockOwned.size() < n) _blockOwned.setSize(n, 0);
		for (size_t i = 0; i < n; i++) _blockOwned[i] = (*block)[i];
		_block = &_blockOwned;
	}
	return *_block;
}

void SlotPose::setupPoseBlock() {
	if (_attachment != NULL) _block = _attachment->hasSetupBlock() ? &_attachment->getSetupBlock() : NULL;
}
