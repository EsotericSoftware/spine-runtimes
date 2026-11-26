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

#include <spine/Animation.h>

#include <spine/ArrayUtils.h>
#include <spine/Event.h>
#include <spine/MathUtil.h>
#include <spine/Skeleton.h>
#include <spine/Timeline.h>

using namespace spine;

Animation::Animation(const String &name) : _timelines(), _timelineIds(), _duration(0), _name(name), _color(1, 1, 1, 1) {
}

Animation::~Animation() {
	ArrayUtils::deleteElements(_timelines);
}

Array<Timeline *> &Animation::getTimelines() {
	return _timelines;
}

void Animation::setTimelines(Array<Timeline *> &timelines) {
	if (&timelines != &_timelines) _timelines.clearAndAddAll(timelines);

	_timelineIds.clear();
	for (size_t i = 0, n = _timelines.size(); i < n; i++) {
		Array<PropertyId> &propertyIds = _timelines[i]->getPropertyIds();
		for (size_t ii = 0; ii < propertyIds.size(); ii++) _timelineIds.put(propertyIds[ii], true);
	}
}

bool Animation::hasTimeline(Array<PropertyId> &ids) {
	for (size_t i = 0; i < ids.size(); i++)
		if (_timelineIds.containsKey(ids[i])) return true;
	return false;
}

float Animation::getDuration() {
	return _duration;
}

void Animation::setDuration(float inValue) {
	_duration = inValue;
}

void Animation::apply(Skeleton &skeleton, float lastTime, float time, bool loop, Array<Event *> *events, float alpha, MixFrom from, bool add,
					  bool mixOut, bool constrained, Array<int> *lastFrames) {
	if (loop && _duration != 0) {
		time = MathUtil::fmod(time, _duration);
		if (lastTime > 0) lastTime = MathUtil::fmod(lastTime, _duration);
	}

	Timeline **timelines = _timelines.buffer();
	size_t n = _timelines.size();
	if (lastFrames == NULL) {
		for (size_t i = 0; i < n; i++) timelines[i]->apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained, 0);
	} else {
		int *frames = lastFrames->buffer();
		for (size_t i = 0; i < n; i++)
			frames[i] = timelines[i]->apply(skeleton, lastTime, time, events, alpha, from, add, mixOut, constrained, frames[i]);
	}
}

const String &Animation::getName() {
	return _name;
}

Color &Animation::getColor() {
	return _color;
}
