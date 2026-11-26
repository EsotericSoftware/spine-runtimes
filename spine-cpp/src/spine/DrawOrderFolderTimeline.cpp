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

#include <spine/DrawOrderFolderTimeline.h>

#include <spine/DrawOrder.h>
#include <spine/Event.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>

using namespace spine;

RTTI_IMPL(DrawOrderFolderTimeline, Timeline)

DrawOrderFolderTimeline::DrawOrderFolderTimeline(size_t frameCount, Array<int> &slots, size_t slotCount) : Timeline(frameCount, 1) {
	Array<PropertyId> ids(slots.size());
	for (size_t i = 0; i < slots.size(); ++i) ids.add(propertyId(Property_DrawOrderFolder, slots[i]));
	setPropertyIds(ids.buffer(), ids.size());

	_slots.addAll(slots);
	_drawOrders.ensureCapacity(frameCount);
	_inFolder.setSize(slotCount, false);
	for (size_t i = 0; i < _slots.size(); ++i) _inFolder[_slots[i]] = true;
	_instant = true;
	for (size_t i = 0; i < frameCount; ++i) {
		Array<int> vec;
		_drawOrders.add(vec);
	}
}

int DrawOrderFolderTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
								   bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(alpha);
	SP_UNUSED(add);
	bool before = mixOut || time < _frames[0];
	if (before && from == MixFrom_Current) return lastFrame;
	DrawOrder &drawOrder = skeleton.getDrawOrder();
	Slot **pose = (constrained ? drawOrder.constrain(true) : drawOrder.getPose()).buffer();
	Slot **setupSlots = skeleton.getSlots().buffer();
	if (before) {
		setup(pose, setupSlots);
		return lastFrame;
	}
	int frame = search(_frames, time, lastFrame);
	Array<int> &order = _drawOrders[frame];
	if (order.size() == 0)
		setup(pose, setupSlots);
	else {
		for (size_t i = 0, found = 0, done = _slots.size();; i++) {
			if (_inFolder[pose[i]->getData().getIndex()]) {
				pose[i] = setupSlots[_slots[order[found]]];
				if (++found == done) break;
			}
		}
	}
	return frame;
}

void DrawOrderFolderTimeline::setup(Slot **pose, Slot **setupSlots) {
	for (size_t i = 0, found = 0, done = _slots.size();; i++) {
		if (_inFolder[pose[i]->getData().getIndex()]) {
			pose[i] = setupSlots[_slots[found]];
			if (++found == done) break;
		}
	}
}

size_t DrawOrderFolderTimeline::getFrameCount() {
	return _frames.size();
}

Array<int> &DrawOrderFolderTimeline::getSlots() {
	return _slots;
}

Array<Array<int>> &DrawOrderFolderTimeline::getDrawOrders() {
	return _drawOrders;
}

void DrawOrderFolderTimeline::setFrame(size_t frame, float time, Array<int> *drawOrder) {
	_frames[frame] = time;
	_drawOrders[frame].clear();
	if (drawOrder != NULL) _drawOrders[frame].addAll(*drawOrder);
}
