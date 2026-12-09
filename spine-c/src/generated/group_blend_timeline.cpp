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

#include "group_blend_timeline.h"
#include <spine/spine.h>

using namespace spine;

spine_group_blend_timeline spine_group_blend_timeline_create(size_t frameCount, size_t bezierCount, int groupIndex) {
	return (spine_group_blend_timeline) new (__FILE__, __LINE__) GroupBlendTimeline(frameCount, bezierCount, groupIndex);
}

void spine_group_blend_timeline_dispose(spine_group_blend_timeline self) {
	delete (GroupBlendTimeline *) self;
}

spine_rtti spine_group_blend_timeline_get_rtti(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return (spine_rtti) &_self->getRTTI();
}

int spine_group_blend_timeline_get_group_index(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getGroupIndex();
}

int spine_group_blend_timeline_apply(spine_group_blend_timeline self, spine_skeleton skeleton, float lastTime, float time,
									 /*@null*/ spine_array_event events, float alpha, spine_mix_from from, bool add, bool mixOut, bool constrained,
									 int lastFrame) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->apply(*((Skeleton *) skeleton), lastTime, time, (Array<Event *> *) events, alpha, (MixFrom) from, add, mixOut, constrained,
						lastFrame);
}

bool spine_group_blend_timeline_set_frame(spine_group_blend_timeline self, int frame, float time, spine_blend_mode mode, spine_blend_mode fallback,
										  bool spill, float amount) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->setFrame(frame, time, (BlendMode) mode, (BlendMode) fallback, spill, amount);
}

void spine_group_blend_timeline_set_linear(spine_group_blend_timeline self, size_t frame) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	_self->setLinear(frame);
}

void spine_group_blend_timeline_set_stepped(spine_group_blend_timeline self, size_t frame) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	_self->setStepped(frame);
}

int spine_group_blend_timeline_get_curve_type(spine_group_blend_timeline self, size_t frame) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getCurveType(frame);
}

void spine_group_blend_timeline_shrink(spine_group_blend_timeline self, size_t bezierCount) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	_self->shrink(bezierCount);
}

void spine_group_blend_timeline_set_bezier(spine_group_blend_timeline self, size_t bezier, size_t frame, float value, float time1, float value1,
										   float cx1, float cy1, float cx2, float cy2, float time2, float value2) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	_self->setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
}

float spine_group_blend_timeline_get_bezier_value(spine_group_blend_timeline self, float time, size_t frameIndex, size_t valueOffset, size_t i) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getBezierValue(time, frameIndex, valueOffset, i);
}

spine_array_float spine_group_blend_timeline_get_curves(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return (spine_array_float) &_self->getCurves();
}

bool spine_group_blend_timeline_get_additive(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getAdditive();
}

bool spine_group_blend_timeline_get_instant(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getInstant();
}

size_t spine_group_blend_timeline_get_frame_entries(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getFrameEntries();
}

size_t spine_group_blend_timeline_get_frame_count(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getFrameCount();
}

spine_array_float spine_group_blend_timeline_get_frames(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return (spine_array_float) &_self->getFrames();
}

float spine_group_blend_timeline_get_duration(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return _self->getDuration();
}

spine_array_property_id spine_group_blend_timeline_get_property_ids(spine_group_blend_timeline self) {
	GroupBlendTimeline *_self = (GroupBlendTimeline *) self;
	return (spine_array_property_id) &_self->getPropertyIds();
}

int spine_group_blend_timeline_search_1(spine_array_float frames, float time, int last) {
	return GroupBlendTimeline::search(*((Array<float> *) frames), time, last);
}

int spine_group_blend_timeline_search_2(spine_array_float frames, float time, int step, int last) {
	return GroupBlendTimeline::search(*((Array<float> *) frames), time, step, last);
}

spine_rtti spine_group_blend_timeline_rtti(void) {
	return (spine_rtti) &GroupBlendTimeline::rtti;
}
