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

#include <spine/EventTimeline.h>

#include <spine/ArrayUtils.h>
#include <spine/Event.h>
#include <spine/Skeleton.h>

using namespace spine;

RTTI_IMPL(EventTimeline, Timeline)

EventTimeline::EventTimeline(size_t frameCount) : Timeline(frameCount, 1) {
	PropertyId ids[] = {propertyId(Property_Event, 0)};
	setPropertyIds(ids, 1);
	_events.setSize(frameCount, NULL);
	_instant = true;
}

EventTimeline::~EventTimeline() {
	ArrayUtils::deleteElements(_events);
}

int EventTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *firedEvents, float alpha, MixFrom from, bool add,
						 bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(alpha);
	SP_UNUSED(from);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	SP_UNUSED(constrained);
	if (firedEvents == NULL) return lastFrame;

	Array<float> &frames = _frames;
	int frameCount = (int) frames.size();

	if (lastTime > time) {// Apply after lastTime for looped animations.
		apply(skeleton, lastTime, 2147483647.0f, firedEvents, 0, MixFrom_Current, false, false, false, lastFrame);
		lastTime = -1.0f;
	} else if (lastTime >= frames[frameCount - 1])// Last time is after last frame.
		return lastFrame;
	if (time < frames[0]) return lastFrame;

	int i;
	if (lastTime < frames[0])
		i = 0;
	else {
		i = search(frames, lastTime, lastFrame) + 1;
		float frameTime = frames[i];
		while (i > 0) {// Fire multiple events with the same frame.
			if (frames[i - 1] != frameTime) break;
			i--;
		}
	}
	for (; i < frameCount && time >= frames[i]; i++) firedEvents->add(_events[i]);
	return i - 1;// time >= frames[0], so at least one frame was passed.
}

void EventTimeline::setFrame(size_t frame, Event &event) {
	_frames[frame] = event.getTime();
	_events[frame] = &event;
}

size_t EventTimeline::getFrameCount() {
	return _frames.size();
}

Array<Event *> &EventTimeline::getEvents() {
	return _events;
}
