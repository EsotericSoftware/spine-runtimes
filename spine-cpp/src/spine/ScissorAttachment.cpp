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

#include <spine/ScissorAttachment.h>

#include <spine/Bone.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>

using namespace spine;

RTTI_IMPL(ScissorAttachment, Attachment)

ScissorAttachment::ScissorAttachment(const String &name) : Attachment(name), _endSlot(NULL), _x(0), _y(0), _color(0.8784f, 0.6118f, 0.1647f, 1) {
	_setupBlock.setSize(2, 0);
}

ScissorAttachment::~ScissorAttachment() {
}

void ScissorAttachment::computeWorldRectangle(Skeleton &skeleton, Slot &slot, float *rectangle, int offset) {
	BonePose &bone = slot.getBone().getAppliedPose();
	Array<float> &block = slot.getAppliedPose().getBlock();
	float sx = skeleton.getScaleX(), sy = skeleton.getScaleY();
	float x1 = bone.getWorldX() + _x * sx, y1 = bone.getWorldY() + _y * sy;
	rectangle[offset] = x1;
	rectangle[offset + 1] = y1;
	rectangle[offset + 2] = x1 + MathUtil::max(block[WIDTH], 0.0f) * sx;
	rectangle[offset + 3] = y1 + MathUtil::max(block[HEIGHT], 0.0f) * sy;
}

SlotData *ScissorAttachment::getEndSlot() {
	return _endSlot;
}

void ScissorAttachment::setEndSlot(SlotData *endSlot) {
	_endSlot = endSlot;
}

float ScissorAttachment::getX() {
	return _x;
}

void ScissorAttachment::setX(float x) {
	_x = x;
}

float ScissorAttachment::getY() {
	return _y;
}

void ScissorAttachment::setY(float y) {
	_y = y;
}

float ScissorAttachment::getWidth() {
	return _setupBlock[WIDTH];
}

void ScissorAttachment::setWidth(float width) {
	_setupBlock[WIDTH] = width;
}

float ScissorAttachment::getHeight() {
	return _setupBlock[HEIGHT];
}

void ScissorAttachment::setHeight(float height) {
	_setupBlock[HEIGHT] = height;
}

Array<float> &ScissorAttachment::getSetupBlock() {
	return _setupBlock;
}

bool ScissorAttachment::hasSetupBlock() {
	return true;
}

Color &ScissorAttachment::getColor() {
	return _color;
}

Attachment &ScissorAttachment::copy() {
	ScissorAttachment *copy = new (__FILE__, __LINE__) ScissorAttachment(getName());
	copyTo(*copy);
	copy->_endSlot = _endSlot;
	copy->_x = _x;
	copy->_y = _y;
	copy->_setupBlock[WIDTH] = _setupBlock[WIDTH];
	copy->_setupBlock[HEIGHT] = _setupBlock[HEIGHT];
	copy->_color.set(_color);
	return *copy;
}
