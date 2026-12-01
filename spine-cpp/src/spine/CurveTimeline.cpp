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

#include <spine/CurveTimeline.h>

#include <spine/MathUtil.h>

using namespace spine;

RTTI_IMPL(CurveTimeline, Timeline)

CurveTimeline::CurveTimeline(size_t frameCount, size_t frameEntries, size_t bezierCount) : Timeline(frameCount, frameEntries) {
	_curves.setSize(frameCount + bezierCount * BEZIER_SIZE, 0);
	if (frameCount > 0) _curves[frameCount - 1] = STEPPED;
}

CurveTimeline::~CurveTimeline() {
}

void CurveTimeline::setLinear(size_t frame) {
	_curves[frame] = LINEAR;
}

void CurveTimeline::setStepped(size_t frame) {
	_curves[frame] = STEPPED;
}

int CurveTimeline::getCurveType(size_t frame) {
	return (int) _curves[frame];
}

void CurveTimeline::shrink(size_t bezierCount) {
	size_t size = getFrameCount() + bezierCount * BEZIER_SIZE;
	if (_curves.size() > size) _curves.setSize(size, 0);
}

void CurveTimeline::setBezier(size_t bezier, size_t frame, float value, float time1, float value1, float cx1, float cy1, float cx2, float cy2,
							  float time2, float value2) {
	size_t i = getFrameCount() + bezier * BEZIER_SIZE;
	if (value == 0) _curves[frame] = (float) (BEZIER + i);
	float tmpx = (time1 - cx1 * 2 + cx2) * 0.03f, tmpy = (value1 - cy1 * 2 + cy2) * 0.03f;
	float dddx = ((cx1 - cx2) * 3 - time1 + time2) * 0.006f, dddy = ((cy1 - cy2) * 3 - value1 + value2) * 0.006f;
	float ddx = tmpx * 2 + dddx, ddy = tmpy * 2 + dddy;
	float dx = (cx1 - time1) * 0.3f + tmpx + dddx * 0.16666667f, dy = (cy1 - value1) * 0.3f + tmpy + dddy * 0.16666667f;
	float x = time1 + dx, y = value1 + dy;
	for (size_t n = i + BEZIER_SIZE; i < n; i += 2) {
		_curves[i] = x;
		_curves[i + 1] = y;
		dx += ddx;
		dy += ddy;
		ddx += dddx;
		ddy += dddy;
		x += dx;
		y += dy;
	}
}

float CurveTimeline::getBezierValue(float time, size_t frameIndex, size_t valueOffset, size_t i) {
	float cx = _curves[i];
	if (cx > time) {
		float x = _frames[frameIndex], y = _frames[frameIndex + valueOffset];
		return y + (time - x) / (cx - x) * (_curves[i + 1] - y);
	}
	size_t n = i + BEZIER_SIZE;
	for (i += 2; i < n; i += 2) {
		cx = _curves[i];
		if (cx >= time) {
			float x = _curves[i - 2], y = _curves[i - 1];
			return y + (time - x) / (cx - x) * (_curves[i + 1] - y);
		}
	}
	frameIndex += getFrameEntries();
	float x = _curves[n - 2], y = _curves[n - 1];
	return y + (time - x) / (_frames[frameIndex] - x) * (_frames[frameIndex + valueOffset] - y);
}

Array<float> &CurveTimeline::getCurves() {
	return _curves;
}

RTTI_IMPL(PercentTimeline, CurveTimeline)

PercentTimeline::PercentTimeline(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, 1, bezierCount) {
}

PercentTimeline::~PercentTimeline() {
}

void PercentTimeline::setBezier(size_t bezier, size_t frame, float value, float time1, float value1, float cx1, float cy1, float cx2, float cy2,
								float time2, float value2) {
	SP_UNUSED(value1);
	SP_UNUSED(value2);
	size_t i = getFrameCount() + bezier * BEZIER_SIZE;
	if (value == 0) _curves[frame] = (float) (BEZIER + i);
	float tmpx = (time1 - cx1 * 2 + cx2) * 0.03f, tmpy = cy2 * 0.03f - cy1 * 0.06f;
	float dddx = ((cx1 - cx2) * 3 - time1 + time2) * 0.006f, dddy = (cy1 - cy2 + 0.33333333f) * 0.018f;
	float ddx = tmpx * 2 + dddx, ddy = tmpy * 2 + dddy;
	float dx = (cx1 - time1) * 0.3f + tmpx + dddx * 0.16666667f, dy = cy1 * 0.3f + tmpy + dddy * 0.16666667f;
	float x = time1 + dx, y = dy;
	for (size_t n = i + BEZIER_SIZE; i < n; i += 2) {
		_curves[i] = x;
		_curves[i + 1] = y;
		dx += ddx;
		dy += ddy;
		ddx += dddx;
		ddy += dddy;
		x += dx;
		y += dy;
	}
}

float PercentTimeline::getCurvePercent(float time, int frame) {
	int i = (int) _curves[frame];
	switch (i) {
		case LINEAR: {
			float x = _frames[frame];
			return (time - x) / (_frames[frame + 1] - x);
		}
		case STEPPED:
			return 0;
		default:
			break;
	}
	i -= BEZIER;
	float cx = _curves[i];
	if (cx > time) {
		float x = _frames[frame];
		return _curves[i + 1] * (time - x) / (cx - x);
	}
	int n = i + BEZIER_SIZE;
	for (i += 2; i < n; i += 2) {
		cx = _curves[i];
		if (cx >= time) {
			float x = _curves[i - 2], y = _curves[i - 1];
			return y + (time - x) / (cx - x) * (_curves[i + 1] - y);
		}
	}
	float x = _curves[n - 2], y = _curves[n - 1];
	return y + (1 - y) * (time - x) / (_frames[frame + 1] - x);
}

RTTI_IMPL(CurveTimeline1, CurveTimeline)

CurveTimeline1::CurveTimeline1(size_t frameCount, size_t bezierCount) : CurveTimeline(frameCount, CurveTimeline1::ENTRIES, bezierCount) {
}

CurveTimeline1::~CurveTimeline1() {
}

void CurveTimeline1::setFrame(size_t frame, float time, float value) {
	frame <<= 1;
	_frames[frame] = time;
	_frames[frame + VALUE] = value;
}

int CurveTimeline1::frame(float time, int lastFrame) {
	return time < _frames[0] ? -1 : search(_frames, time, ENTRIES, lastFrame);
}

float CurveTimeline1::getCurveValue(float time) {
	return getCurveValue(time, search(_frames, time, ENTRIES, 0));
}

float CurveTimeline1::getCurveValue(float time, int frame) {
	int curveType = (int) _curves[frame >> 1];
	switch (curveType) {
		case LINEAR: {
			float before = _frames[frame], value = _frames[frame + VALUE];
			return value + (time - before) / (_frames[frame + ENTRIES] - before) * (_frames[frame + ENTRIES + VALUE] - value);
		}
		case STEPPED:
			return _frames[frame + VALUE];
		default:
			return getBezierValue(time, frame, VALUE, curveType - BEZIER);
	}
}

float CurveTimeline1::getRelativeValue(float time, int frame, float alpha, MixFrom from, bool add, float current, float setup) {
	if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
	float value = getCurveValue(time, frame);
	return from == MixFrom_Setup ? setup + value * alpha : current + (add ? value : value + setup - current) * alpha;
}

float CurveTimeline1::getAbsoluteValue(float time, int frame, float alpha, MixFrom from, bool add, float current, float setup) {
	if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
	float value = getCurveValue(time, frame);
	return from == MixFrom_Setup ? setup + (add ? value : value - setup) * alpha : current + (add ? value : value - current) * alpha;
}

float CurveTimeline1::getAbsoluteValue(float time, int frame, float alpha, MixFrom from, bool add, float current, float setup, float value) {
	SP_UNUSED(time);
	if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
	return from == MixFrom_Setup ? setup + (add ? value : value - setup) * alpha : current + (add ? value : value - current) * alpha;
}

float CurveTimeline1::getScaleValue(float time, int frame, float alpha, MixFrom from, bool add, bool mixOut, float current, float setup) {
	if (frame < 0) return beforeFirstKey(from, alpha, current, setup);
	float value = getCurveValue(time, frame) * setup;
	if (alpha == 1 && !add) return value;
	float baseValue = from == MixFrom_Setup ? setup : current;
	if (add) return baseValue + (value - setup) * alpha;
	if (mixOut) return baseValue + (MathUtil::abs(value) * MathUtil::sign(baseValue) - baseValue) * alpha;
	baseValue = MathUtil::abs(baseValue) * MathUtil::sign(value);
	return baseValue + (value - baseValue) * alpha;
}

float CurveTimeline1::beforeFirstKey(MixFrom from, float alpha, float current, float setup) {
	switch (from) {
		case MixFrom_Setup:
			return setup;
		case MixFrom_First:
			return current + (setup - current) * alpha;
		default:
			return current;
	}
}
