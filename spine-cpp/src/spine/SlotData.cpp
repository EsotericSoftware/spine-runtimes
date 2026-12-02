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

#include <spine/SlotData.h>
#include <spine/SlotPose.h>
#include <spine/BoneData.h>

#include <assert.h>

using namespace spine;

SlotData::SlotData(int index, const String &name, BoneData &boneData)
	: PosedDataGeneric<SlotPose>(name), _index(index), _boneData(boneData), _attachmentName(), _blendMode(BlendMode_Normal),
	  _blendFallback(BlendMode_Normal), _blendSpill(false), _visible(true) {
	assert(index >= 0);
}

int SlotData::getIndex() {
	return _index;
}

BoneData &SlotData::getBoneData() {
	return _boneData;
}

void SlotData::setAttachmentName(const String &attachmentName) {
	_attachmentName = attachmentName;
}

const String &SlotData::getAttachmentName() {
	return _attachmentName;
}

Array<GroupData *> &SlotData::getGroups() {
	return _groups;
}

BlendMode SlotData::getBlendMode() {
	return _blendMode;
}

void SlotData::setBlendMode(BlendMode blendMode) {
	_blendMode = blendMode;
}

BlendMode SlotData::getBlendFallback() {
	return _blendFallback;
}

bool SlotData::setBlendFallback(BlendMode blendFallback) {
	if (BlendMode_isSpecial(blendFallback)) return false;
	_blendFallback = blendFallback;
	return true;
}

bool SlotData::getBlendSpill() {
	return _blendSpill;
}

void SlotData::setBlendSpill(bool blendSpill) {
	_blendSpill = blendSpill;
}

bool SlotData::getVisible() {
	return _visible;
}

void SlotData::setVisible(bool visible) {
	_visible = visible;
}