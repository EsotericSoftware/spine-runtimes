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

#include "slot_curve_timeline.h"
#include <spine/spine.h>

using namespace spine;

void spine_slot_curve_timeline_dispose(spine_slot_curve_timeline self) {
	delete (SlotCurveTimeline *) self;
}

spine_rtti spine_slot_curve_timeline_get_rtti(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return (spine_rtti) &_self->getRTTI();
}

void spine_slot_curve_timeline_apply(spine_slot_curve_timeline self, spine_skeleton skeleton, float lastTime, float time,
									 /*@null*/ spine_array_event events, float alpha, spine_mix_from from, bool add, bool out, bool appliedPose) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	_self->apply(*((Skeleton *) skeleton), lastTime, time, (Array<Event *> *) events, alpha, (MixFrom) from, add, out, appliedPose);
}

int spine_slot_curve_timeline_get_slot_index(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getSlotIndex();
}

void spine_slot_curve_timeline_set_slot_index(spine_slot_curve_timeline self, int inValue) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	_self->setSlotIndex(inValue);
}

void spine_slot_curve_timeline_set_linear(spine_slot_curve_timeline self, size_t frame) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	_self->setLinear(frame);
}

void spine_slot_curve_timeline_set_stepped(spine_slot_curve_timeline self, size_t frame) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	_self->setStepped(frame);
}

void spine_slot_curve_timeline_set_bezier(spine_slot_curve_timeline self, size_t bezier, size_t frame, float value, float time1, float value1,
										  float cx1, float cy1, float cx2, float cy2, float time2, float value2) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	_self->setBezier(bezier, frame, value, time1, value1, cx1, cy1, cx2, cy2, time2, value2);
}

float spine_slot_curve_timeline_get_bezier_value(spine_slot_curve_timeline self, float time, size_t frame, size_t valueOffset, size_t i) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getBezierValue(time, frame, valueOffset, i);
}

spine_array_float spine_slot_curve_timeline_get_curves(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return (spine_array_float) &_self->getCurves();
}

bool spine_slot_curve_timeline_get_additive(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getAdditive();
}

bool spine_slot_curve_timeline_get_instant(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getInstant();
}

size_t spine_slot_curve_timeline_get_frame_entries(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getFrameEntries();
}

size_t spine_slot_curve_timeline_get_frame_count(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getFrameCount();
}

spine_array_float spine_slot_curve_timeline_get_frames(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return (spine_array_float) &_self->getFrames();
}

float spine_slot_curve_timeline_get_duration(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return _self->getDuration();
}

spine_array_property_id spine_slot_curve_timeline_get_property_ids(spine_slot_curve_timeline self) {
	SlotCurveTimeline *_self = (SlotCurveTimeline *) self;
	return (spine_array_property_id) &_self->getPropertyIds();
}

spine_rtti spine_slot_curve_timeline_rtti(void) {
	return (spine_rtti) &SlotCurveTimeline::rtti;
}
