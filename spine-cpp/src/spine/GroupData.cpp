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

#include <spine/GroupData.h>

using namespace spine;

GroupData::GroupData(int index, const String &name)
	: PosedDataGeneric<GroupPose>(name), _index(index), _clipSlot(NULL), _clipGroup(NULL), _combine(false), _clipInverse(false),
	  _clipLuminance(false), _blendSpill(false), _blendMode(BlendMode_Normal), _blendFallback(BlendMode_Normal), _visible(true) {
}

int GroupData::getIndex() {
	return _index;
}

SlotData *GroupData::getClipSlot() {
	return _clipSlot;
}

void GroupData::setClipSlot(SlotData *clipSlot) {
	_clipSlot = clipSlot;
	if (clipSlot != NULL) _clipGroup = NULL;
}

GroupData *GroupData::getClipGroup() {
	return _clipGroup;
}

void GroupData::setClipGroup(GroupData *clipGroup) {
	_clipGroup = clipGroup;
	if (clipGroup != NULL) _clipSlot = NULL;
}

bool GroupData::getCombine() {
	return _combine;
}

void GroupData::setCombine(bool combine) {
	_combine = combine;
}

BlendMode GroupData::getBlendMode() {
	return _blendMode;
}

void GroupData::setBlendMode(BlendMode blendMode) {
	_blendMode = blendMode;
}

BlendMode GroupData::getBlendFallback() {
	return _blendFallback;
}

bool GroupData::setBlendFallback(BlendMode blendFallback) {
	if (BlendMode_isSpecial(blendFallback)) return false;
	_blendFallback = blendFallback;
	return true;
}

bool GroupData::getBlendSpill() {
	return _blendSpill;
}

void GroupData::setBlendSpill(bool blendSpill) {
	_blendSpill = blendSpill;
}

bool GroupData::getClipInverse() {
	return _clipInverse;
}

void GroupData::setClipInverse(bool clipInverse) {
	_clipInverse = clipInverse;
}

bool GroupData::getClipLuminance() {
	return _clipLuminance;
}

void GroupData::setClipLuminance(bool clipLuminance) {
	_clipLuminance = clipLuminance;
}

bool GroupData::getVisible() {
	return _visible;
}

void GroupData::setVisible(bool visible) {
	_visible = visible;
}
