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

#include "range_constraint_mix_timeline.h"
#include <spine/spine.h>

using namespace spine;

spine_range_constraint_mix_timeline spine_range_constraint_mix_timeline_create(size_t frameCount, size_t bezierCount, int constraintIndex) {
	return (spine_range_constraint_mix_timeline) new (__FILE__, __LINE__) RangeConstraintMixTimeline(frameCount, bezierCount, constraintIndex);
}

void spine_range_constraint_mix_timeline_dispose(spine_range_constraint_mix_timeline self) {
	delete (RangeConstraintMixTimeline *) self;
}

spine_rtti spine_range_constraint_mix_timeline_get_rtti(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return (spine_rtti) &_self->getRTTI();
}

int spine_range_constraint_mix_timeline_apply(spine_range_constraint_mix_timeline self, spine_skeleton skeleton, float lastTime, float time,
											  /*@null*/ spine_array_event events, float alpha, spine_mix_from from, bool add, bool mixOut,
											  bool constrained, int lastFrame) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->apply(*((Skeleton *) skeleton), lastTime, time, (Array<Event *> *) events, alpha, (MixFrom) from, add, mixOut, constrained,
						lastFrame);
}

int spine_range_constraint_mix_timeline_get_constraint_index(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getConstraintIndex();
}

void spine_range_constraint_mix_timeline_set_frame(spine_range_constraint_mix_timeline self, size_t frame, float time, float value) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	_self->setFrame(frame, time, value);
}

int spine_range_constraint_mix_timeline_frame(spine_range_constraint_mix_timeline self, float time, int lastFrame) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->frame(time, lastFrame);
}

float spine_range_constraint_mix_timeline_get_curve_value_1(spine_range_constraint_mix_timeline self, float time) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getCurveValue(time);
}

float spine_range_constraint_mix_timeline_get_curve_value_2(spine_range_constraint_mix_timeline self, float time, int frame) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getCurveValue(time, frame);
}

float spine_range_constraint_mix_timeline_get_relative_value(spine_range_constraint_mix_timeline self, float time, int frame, float alpha,
															 spine_mix_from from, bool add, float current, float setup) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getRelativeValue(time, frame, alpha, (MixFrom) from, add, current, setup);
}

float spine_range_constraint_mix_timeline_get_absolute_value_1(spine_range_constraint_mix_timeline self, float time, int frame, float alpha,
															   spine_mix_from from, bool add, float current, float setup) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getAbsoluteValue(time, frame, alpha, (MixFrom) from, add, current, setup);
}

float spine_range_constraint_mix_timeline_get_absolute_value_2(spine_range_constraint_mix_timeline self, float time, int frame, float alpha,
															   spine_mix_from from, bool add, float current, float setup, float value) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getAbsoluteValue(time, frame, alpha, (MixFrom) from, add, current, setup, value);
}

float spine_range_constraint_mix_timeline_get_scale_value(spine_range_constraint_mix_timeline self, float time, int frame, float alpha,
														  spine_mix_from from, bool add, bool mixOut, float current, float setup) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getScaleValue(time, frame, alpha, (MixFrom) from, add, mixOut, current, setup);
}

void spine_range_constraint_mix_timeline_set_linear(spine_range_constraint_mix_timeline self, size_t frame) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	_self->setLinear(frame);
}

void spine_range_constraint_mix_timeline_set_stepped(spine_range_constraint_mix_timeline self, size_t frame) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	_self->setStepped(frame);
}

int spine_range_constraint_mix_timeline_get_curve_type(spine_range_constraint_mix_timeline self, size_t frame) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getCurveType(frame);
}

void spine_range_constraint_mix_timeline_shrink(spine_range_constraint_mix_timeline self, size_t bezierCount) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	_self->shrink(bezierCount);
}

void spine_range_constraint_mix_timeline_set_bezier(spine_range_constraint_mix_timeline self, size_t bezier, size_t frame, float value, float time1,
													float value1, float cx1, float cy1, float cx2, float cy2, float time2, float value2) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	_self->setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
}

float spine_range_constraint_mix_timeline_get_bezier_value(spine_range_constraint_mix_timeline self, float time, size_t frameIndex,
														   size_t valueOffset, size_t i) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getBezierValue(time, frameIndex, valueOffset, i);
}

spine_array_float spine_range_constraint_mix_timeline_get_curves(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return (spine_array_float) &_self->getCurves();
}

bool spine_range_constraint_mix_timeline_get_additive(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getAdditive();
}

bool spine_range_constraint_mix_timeline_get_instant(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getInstant();
}

size_t spine_range_constraint_mix_timeline_get_frame_entries(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getFrameEntries();
}

size_t spine_range_constraint_mix_timeline_get_frame_count(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getFrameCount();
}

spine_array_float spine_range_constraint_mix_timeline_get_frames(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return (spine_array_float) &_self->getFrames();
}

float spine_range_constraint_mix_timeline_get_duration(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return _self->getDuration();
}

spine_array_property_id spine_range_constraint_mix_timeline_get_property_ids(spine_range_constraint_mix_timeline self) {
	RangeConstraintMixTimeline *_self = (RangeConstraintMixTimeline *) self;
	return (spine_array_property_id) &_self->getPropertyIds();
}

int spine_range_constraint_mix_timeline_search_1(spine_array_float frames, float time, int last) {
	return RangeConstraintMixTimeline::search(*((Array<float> *) frames), time, last);
}

int spine_range_constraint_mix_timeline_search_2(spine_array_float frames, float time, int step, int last) {
	return RangeConstraintMixTimeline::search(*((Array<float> *) frames), time, step, last);
}

spine_rtti spine_range_constraint_mix_timeline_rtti(void) {
	return (spine_rtti) &RangeConstraintMixTimeline::rtti;
}
