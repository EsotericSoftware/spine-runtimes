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

#include <spine/ColorTimeline.h>

#include <spine/Bone.h>
#include <spine/Event.h>
#include <spine/Group.h>
#include <spine/GroupData.h>
#include <spine/GroupPose.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>
#include <spine/SlotPose.h>

using namespace spine;

static inline float clamp01(float v) {
	return v < 0 ? 0 : (v > 1 ? 1 : v);
}

RTTI_IMPL(RGBATimeline, CurveTimeline)

RGBATimeline::RGBATimeline(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, ENTRIES, bezierCount) {
}

RGBATimeline::~RGBATimeline() {
}

void RGBATimeline::setFrame(int frame, float time, float r, float g, float b, float a) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + 1] = r;
	_frames[frame + 2] = g;
	_frames[frame + 3] = b;
	_frames[frame + 4] = a;
}

int RGBATimeline::_apply(Color &color, Color &setup, float time, float alpha, MixFrom from, int lastFrame) {
	enum {
		R = 1,
		G = 2,
		B = 3,
		A = 4
	};
	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				color.set(setup);
				break;
			case MixFrom_First:
				color.add((setup.r - color.r) * alpha, (setup.g - color.g) * alpha, (setup.b - color.b) * alpha, (setup.a - color.a) * alpha);
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float r, g, b, a;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			a = frames[i + A];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			r += (frames[i + ENTRIES + R] - r) * t;
			g += (frames[i + ENTRIES + G] - g) * t;
			b += (frames[i + ENTRIES + B] - b) * t;
			a += (frames[i + ENTRIES + A] - a) * t;
			break;
		}
		case STEPPED:
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			a = frames[i + A];
			break;
		default:
			r = getBezierValue(time, i, R, curveType - BEZIER);
			g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
			b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
			a = getBezierValue(time, i, A, curveType + BEZIER_SIZE * 3 - BEZIER);
	}

	if (alpha == 1)
		color.set(r, g, b, a);
	else {
		if (from == MixFrom_Setup) {
			color.set(setup.r + (r - setup.r) * alpha, setup.g + (g - setup.g) * alpha, setup.b + (b - setup.b) * alpha,
					  setup.a + (a - setup.a) * alpha);
		} else
			color.add((r - color.r) * alpha, (g - color.g) * alpha, (b - color.b) * alpha, (a - color.a) * alpha);
	}
	return i;
}

RTTI_IMPL(RGBTimeline, CurveTimeline)

RGBTimeline::RGBTimeline(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, ENTRIES, bezierCount) {
}

RGBTimeline::~RGBTimeline() {
}

void RGBTimeline::setFrame(int frame, float time, float r, float g, float b) {
	frame <<= 2;
	_frames[frame] = time;
	_frames[frame + 1] = r;
	_frames[frame + 2] = g;
	_frames[frame + 3] = b;
}

int RGBTimeline::_apply(Color &color, Color &setup, float time, float alpha, MixFrom from, int lastFrame) {
	enum {
		R = 1,
		G = 2,
		B = 3
	};
	float r, g, b;
	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				color.r = setup.r;
				color.g = setup.g;
				color.b = setup.b;
				break;
			case MixFrom_First:
				color.r += (setup.r - color.r) * alpha;
				color.g += (setup.g - color.g) * alpha;
				color.b += (setup.b - color.b) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i >> 2];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			r += (frames[i + ENTRIES + R] - r) * t;
			g += (frames[i + ENTRIES + G] - g) * t;
			b += (frames[i + ENTRIES + B] - b) * t;
			break;
		}
		case STEPPED:
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			break;
		default:
			r = getBezierValue(time, i, R, curveType - BEZIER);
			g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
			b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
	}

	if (alpha != 1) {
		if (from == MixFrom_Setup) {
			r = setup.r + (r - setup.r) * alpha;
			g = setup.g + (g - setup.g) * alpha;
			b = setup.b + (b - setup.b) * alpha;
		} else {
			r = color.r + (r - color.r) * alpha;
			g = color.g + (g - color.g) * alpha;
			b = color.b + (b - color.b) * alpha;
		}
	}
	color.r = clamp01(r);
	color.g = clamp01(g);
	color.b = clamp01(b);
	return i;
}

RTTI_IMPL(AlphaTimeline, CurveTimeline1)

AlphaTimeline::AlphaTimeline(size_t frameCount, size_t bezierCount) : CurveTimeline1(frameCount, bezierCount) {
}

AlphaTimeline::~AlphaTimeline() {
}

int AlphaTimeline::_apply(Color &color, Color &setup, float time, float alpha, MixFrom from, int lastFrame) {
	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				color.a = setup.a;
				break;
			case MixFrom_First:
				color.a += (setup.a - color.a) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	int frame = search(frames, time, ENTRIES, lastFrame);
	float a = getCurveValue(time, frame);
	if (alpha != 1) {
		if (from == MixFrom_Setup)
			a = setup.a + (a - setup.a) * alpha;
		else
			a = color.a + (a - color.a) * alpha;
	}
	color.a = clamp01(a);
	return frame;
}

RTTI_IMPL(RGBA2Timeline, CurveTimeline)

RGBA2Timeline::RGBA2Timeline(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, ENTRIES, bezierCount) {
}

RGBA2Timeline::~RGBA2Timeline() {
}

void RGBA2Timeline::setFrame(int frame, float time, float r, float g, float b, float a, float r2, float g2, float b2) {
	frame <<= 3;
	_frames[frame] = time;
	_frames[frame + 1] = r;
	_frames[frame + 2] = g;
	_frames[frame + 3] = b;
	_frames[frame + 4] = a;
	_frames[frame + 5] = r2;
	_frames[frame + 6] = g2;
	_frames[frame + 7] = b2;
}

int RGBA2Timeline::_apply(Color &light, Color &dark, Color &setupLight, Color &setupDark, float time, float alpha, MixFrom from, int lastFrame) {
	enum {
		R = 1,
		G = 2,
		B = 3,
		A = 4,
		R2 = 5,
		G2 = 6,
		B2 = 7
	};
	float r2, g2, b2;
	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				light.set(setupLight);
				dark.r = setupDark.r;
				dark.g = setupDark.g;
				dark.b = setupDark.b;
				break;
			case MixFrom_First:
				light.add((setupLight.r - light.r) * alpha, (setupLight.g - light.g) * alpha, (setupLight.b - light.b) * alpha,
						  (setupLight.a - light.a) * alpha);
				dark.r += (setupDark.r - dark.r) * alpha;
				dark.g += (setupDark.g - dark.g) * alpha;
				dark.b += (setupDark.b - dark.b) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	float r, g, b, a;
	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i >> 3];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			a = frames[i + A];
			r2 = frames[i + R2];
			g2 = frames[i + G2];
			b2 = frames[i + B2];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			r += (frames[i + ENTRIES + R] - r) * t;
			g += (frames[i + ENTRIES + G] - g) * t;
			b += (frames[i + ENTRIES + B] - b) * t;
			a += (frames[i + ENTRIES + A] - a) * t;
			r2 += (frames[i + ENTRIES + R2] - r2) * t;
			g2 += (frames[i + ENTRIES + G2] - g2) * t;
			b2 += (frames[i + ENTRIES + B2] - b2) * t;
			break;
		}
		case STEPPED:
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			a = frames[i + A];
			r2 = frames[i + R2];
			g2 = frames[i + G2];
			b2 = frames[i + B2];
			break;
		default:
			r = getBezierValue(time, i, R, curveType - BEZIER);
			g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
			b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
			a = getBezierValue(time, i, A, curveType + BEZIER_SIZE * 3 - BEZIER);
			r2 = getBezierValue(time, i, R2, curveType + BEZIER_SIZE * 4 - BEZIER);
			g2 = getBezierValue(time, i, G2, curveType + BEZIER_SIZE * 5 - BEZIER);
			b2 = getBezierValue(time, i, B2, curveType + BEZIER_SIZE * 6 - BEZIER);
	}

	if (alpha == 1)
		light.set(r, g, b, a);
	else if (from == MixFrom_Setup) {
		light.set(setupLight.r + (r - setupLight.r) * alpha, setupLight.g + (g - setupLight.g) * alpha, setupLight.b + (b - setupLight.b) * alpha,
				  setupLight.a + (a - setupLight.a) * alpha);
		r2 = setupDark.r + (r2 - setupDark.r) * alpha;
		g2 = setupDark.g + (g2 - setupDark.g) * alpha;
		b2 = setupDark.b + (b2 - setupDark.b) * alpha;
	} else {
		light.add((r - light.r) * alpha, (g - light.g) * alpha, (b - light.b) * alpha, (a - light.a) * alpha);
		r2 = dark.r + (r2 - dark.r) * alpha;
		g2 = dark.g + (g2 - dark.g) * alpha;
		b2 = dark.b + (b2 - dark.b) * alpha;
	}
	dark.r = clamp01(r2);
	dark.g = clamp01(g2);
	dark.b = clamp01(b2);
	return i;
}

RTTI_IMPL(RGB2Timeline, CurveTimeline)

RGB2Timeline::RGB2Timeline(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, ENTRIES, bezierCount) {
}

RGB2Timeline::~RGB2Timeline() {
}

void RGB2Timeline::setFrame(int frame, float time, float r, float g, float b, float r2, float g2, float b2) {
	frame *= ENTRIES;
	_frames[frame] = time;
	_frames[frame + 1] = r;
	_frames[frame + 2] = g;
	_frames[frame + 3] = b;
	_frames[frame + 4] = r2;
	_frames[frame + 5] = g2;
	_frames[frame + 6] = b2;
}

int RGB2Timeline::_apply(Color &light, Color &dark, Color &setupLight, Color &setupDark, float time, float alpha, MixFrom from, int lastFrame) {
	enum {
		R = 1,
		G = 2,
		B = 3,
		R2 = 4,
		G2 = 5,
		B2 = 6
	};
	float r, g, b, r2, g2, b2;
	Array<float> &frames = _frames;
	if (time < frames[0]) {
		switch (from) {
			case MixFrom_Setup:
				light.r = setupLight.r;
				light.g = setupLight.g;
				light.b = setupLight.b;
				dark.r = setupDark.r;
				dark.g = setupDark.g;
				dark.b = setupDark.b;
				break;
			case MixFrom_First:
				light.r += (setupLight.r - light.r) * alpha;
				light.g += (setupLight.g - light.g) * alpha;
				light.b += (setupLight.b - light.b) * alpha;
				dark.r += (setupDark.r - dark.r) * alpha;
				dark.g += (setupDark.g - dark.g) * alpha;
				dark.b += (setupDark.b - dark.b) * alpha;
				break;
			default:
				break;
		}
		return lastFrame;
	}

	int i = search(frames, time, ENTRIES, lastFrame), curveType = (int) _curves[i / ENTRIES];
	switch (curveType) {
		case LINEAR: {
			float before = frames[i];
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			r2 = frames[i + R2];
			g2 = frames[i + G2];
			b2 = frames[i + B2];
			float t = (time - before) / (frames[i + ENTRIES] - before);
			r += (frames[i + ENTRIES + R] - r) * t;
			g += (frames[i + ENTRIES + G] - g) * t;
			b += (frames[i + ENTRIES + B] - b) * t;
			r2 += (frames[i + ENTRIES + R2] - r2) * t;
			g2 += (frames[i + ENTRIES + G2] - g2) * t;
			b2 += (frames[i + ENTRIES + B2] - b2) * t;
			break;
		}
		case STEPPED:
			r = frames[i + R];
			g = frames[i + G];
			b = frames[i + B];
			r2 = frames[i + R2];
			g2 = frames[i + G2];
			b2 = frames[i + B2];
			break;
		default:
			r = getBezierValue(time, i, R, curveType - BEZIER);
			g = getBezierValue(time, i, G, curveType + BEZIER_SIZE - BEZIER);
			b = getBezierValue(time, i, B, curveType + BEZIER_SIZE * 2 - BEZIER);
			r2 = getBezierValue(time, i, R2, curveType + BEZIER_SIZE * 3 - BEZIER);
			g2 = getBezierValue(time, i, G2, curveType + BEZIER_SIZE * 4 - BEZIER);
			b2 = getBezierValue(time, i, B2, curveType + BEZIER_SIZE * 5 - BEZIER);
	}

	if (alpha != 1) {
		if (from == MixFrom_Setup) {
			r = setupLight.r + (r - setupLight.r) * alpha;
			g = setupLight.g + (g - setupLight.g) * alpha;
			b = setupLight.b + (b - setupLight.b) * alpha;
			r2 = setupDark.r + (r2 - setupDark.r) * alpha;
			g2 = setupDark.g + (g2 - setupDark.g) * alpha;
			b2 = setupDark.b + (b2 - setupDark.b) * alpha;
		} else {
			r = light.r + (r - light.r) * alpha;
			g = light.g + (g - light.g) * alpha;
			b = light.b + (b - light.b) * alpha;
			r2 = dark.r + (r2 - dark.r) * alpha;
			g2 = dark.g + (g2 - dark.g) * alpha;
			b2 = dark.b + (b2 - dark.b) * alpha;
		}
	}
	light.r = clamp01(r);
	light.g = clamp01(g);
	light.b = clamp01(b);
	dark.r = clamp01(r2);
	dark.g = clamp01(g2);
	dark.b = clamp01(b2);
	return i;
}

RTTI_IMPL_MULTI(SlotRGBATimeline, RGBATimeline, SlotTimeline)

SlotRGBATimeline::SlotRGBATimeline(size_t frameCount, size_t bezierCount, int slotIndex)
	: RGBATimeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_Rgb, slotIndex), propertyId(Property_Alpha, slotIndex)};
	setPropertyIds(ids, 2);
}

SlotRGBATimeline::~SlotRGBATimeline() {
}

int SlotRGBATimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;
	SlotPose &pose = constrained ? slot->constrain(skeleton) : slot->getPose();
	SlotPose &setup = slot->getData().getSetupPose();
	return _apply(pose.getColor(), setup.getColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(GroupRGBATimeline, RGBATimeline, GroupTimeline)

GroupRGBATimeline::GroupRGBATimeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: RGBATimeline(frameCount, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupRgb, groupIndex), propertyId(Property_GroupAlpha, groupIndex)};
	setPropertyIds(ids, 2);
}

GroupRGBATimeline::~GroupRGBATimeline() {
}

int GroupRGBATimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	GroupPose &setup = group->getData().getSetupPose();
	return _apply(pose.getColor(), setup.getColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(SlotRGBTimeline, RGBTimeline, SlotTimeline)

SlotRGBTimeline::SlotRGBTimeline(size_t frameCount, size_t bezierCount, int slotIndex)
	: RGBTimeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_Rgb, slotIndex)};
	setPropertyIds(ids, 1);
}

SlotRGBTimeline::~SlotRGBTimeline() {
}

int SlotRGBTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
						   bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;
	SlotPose &pose = constrained ? slot->constrain(skeleton) : slot->getPose();
	SlotPose &setup = slot->getData().getSetupPose();
	return _apply(pose.getColor(), setup.getColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(GroupRGBTimeline, RGBTimeline, GroupTimeline)

GroupRGBTimeline::GroupRGBTimeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: RGBTimeline(frameCount, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupRgb, groupIndex)};
	setPropertyIds(ids, 1);
}

GroupRGBTimeline::~GroupRGBTimeline() {
}

int GroupRGBTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	GroupPose &setup = group->getData().getSetupPose();
	return _apply(pose.getColor(), setup.getColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(SlotAlphaTimeline, AlphaTimeline, SlotTimeline)

SlotAlphaTimeline::SlotAlphaTimeline(size_t frameCount, size_t bezierCount, int slotIndex)
	: AlphaTimeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_Alpha, slotIndex)};
	setPropertyIds(ids, 1);
}

SlotAlphaTimeline::~SlotAlphaTimeline() {
}

int SlotAlphaTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;
	SlotPose &pose = constrained ? slot->constrain(skeleton) : slot->getPose();
	SlotPose &setup = slot->getData().getSetupPose();
	return _apply(pose.getColor(), setup.getColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(GroupAlphaTimeline, AlphaTimeline, GroupTimeline)

GroupAlphaTimeline::GroupAlphaTimeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: AlphaTimeline(frameCount, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupAlpha, groupIndex)};
	setPropertyIds(ids, 1);
}

GroupAlphaTimeline::~GroupAlphaTimeline() {
}

int GroupAlphaTimeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
							  bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	GroupPose &setup = group->getData().getSetupPose();
	return _apply(pose.getColor(), setup.getColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(SlotRGBA2Timeline, RGBA2Timeline, SlotTimeline)

SlotRGBA2Timeline::SlotRGBA2Timeline(size_t frameCount, size_t bezierCount, int slotIndex)
	: RGBA2Timeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_Rgb, slotIndex), propertyId(Property_Alpha, slotIndex), propertyId(Property_Rgb2, slotIndex)};
	setPropertyIds(ids, 3);
}

SlotRGBA2Timeline::~SlotRGBA2Timeline() {
}

int SlotRGBA2Timeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;
	SlotPose &pose = constrained ? slot->constrain(skeleton) : slot->getPose();
	SlotPose &setup = slot->getData().getSetupPose();
	return _apply(pose.getColor(), pose.getDarkColor(), setup.getColor(), setup.getDarkColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(GroupRGBA2Timeline, RGBA2Timeline, GroupTimeline)

GroupRGBA2Timeline::GroupRGBA2Timeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: RGBA2Timeline(frameCount, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupRgb, groupIndex), propertyId(Property_GroupAlpha, groupIndex),
						propertyId(Property_GroupRgb2, groupIndex)};
	setPropertyIds(ids, 3);
}

GroupRGBA2Timeline::~GroupRGBA2Timeline() {
}

int GroupRGBA2Timeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add,
							  bool mixOut, bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	GroupPose &setup = group->getData().getSetupPose();
	return _apply(pose.getColor(), pose.getDarkColor(), setup.getColor(), setup.getDarkColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(SlotRGB2Timeline, RGB2Timeline, SlotTimeline)

SlotRGB2Timeline::SlotRGB2Timeline(size_t frameCount, size_t bezierCount, int slotIndex)
	: RGB2Timeline(frameCount, bezierCount), SlotTimeline(), _slotIndex(slotIndex) {
	PropertyId ids[] = {propertyId(Property_Rgb, slotIndex), propertyId(Property_Rgb2, slotIndex)};
	setPropertyIds(ids, 2);
}

SlotRGB2Timeline::~SlotRGB2Timeline() {
}

int SlotRGB2Timeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Slot *slot = skeleton.getSlots()[_slotIndex];
	if (!slot->getBone().isActive()) return lastFrame;
	SlotPose &pose = constrained ? slot->constrain(skeleton) : slot->getPose();
	SlotPose &setup = slot->getData().getSetupPose();
	return _apply(pose.getColor(), pose.getDarkColor(), setup.getColor(), setup.getDarkColor(), time, alpha, from, lastFrame);
}

RTTI_IMPL_MULTI(GroupRGB2Timeline, RGB2Timeline, GroupTimeline)

GroupRGB2Timeline::GroupRGB2Timeline(size_t frameCount, size_t bezierCount, int groupIndex)
	: RGB2Timeline(frameCount, bezierCount), GroupTimeline(), _groupIndex(groupIndex) {
	PropertyId ids[] = {propertyId(Property_GroupRgb, groupIndex), propertyId(Property_GroupRgb2, groupIndex)};
	setPropertyIds(ids, 2);
}

GroupRGB2Timeline::~GroupRGB2Timeline() {
}

int GroupRGB2Timeline::apply(Skeleton &skeleton, float lastTime, float time, Array<Event *> *events, float alpha, MixFrom from, bool add, bool mixOut,
							 bool constrained, int lastFrame) {
	SP_UNUSED(lastTime);
	SP_UNUSED(events);
	SP_UNUSED(add);
	SP_UNUSED(mixOut);
	if (constrained && from == MixFrom_Current && time < _frames[0]) return lastFrame;
	Group *group = skeleton.getGroups()[_groupIndex];
	GroupPose &pose = constrained ? group->constrain(skeleton) : group->getPose();
	GroupPose &setup = group->getData().getSetupPose();
	return _apply(pose.getColor(), pose.getDarkColor(), setup.getColor(), setup.getDarkColor(), time, alpha, from, lastFrame);
}
