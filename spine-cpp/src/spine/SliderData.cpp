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

#include <spine/SliderData.h>
#include <spine/VertexSource.h>
#include <spine/Slider.h>
#include <spine/Skeleton.h>
#include <spine/ArrayUtils.h>
#include <spine/TransformConstraintData.h>

using namespace spine;

RTTI_IMPL(SliderData, ConstraintData)

SliderData::SliderData(const String &name)
	: ConstraintDataGeneric<Slider, SliderPose>(name), _animation(NULL), _additive(false), _loop(false), _bone(NULL), _relative(NULL),
	  _vertexSource(NULL), _property(NULL), _offset(0.0f), _scale(0.0f), _max(0.0f), _softness(0.0f), _local(false) {
}

SliderData::~SliderData() {
	if (_property) {
		ArrayUtils::deleteElements(_property->_to);
		delete _property;
		_property = NULL;
	}
	delete _vertexSource;
}

VertexSource *SliderData::getVertexSource() {
	return _vertexSource;
}

void SliderData::setVertexSource(VertexSource *vertexSource) {
	if (_vertexSource != vertexSource) delete _vertexSource;
	_vertexSource = vertexSource;
}

BoneData *SliderData::getRelative() {
	return _relative;
}

void SliderData::setRelative(BoneData *relative) {
	_relative = relative;
}

float SliderData::getSoftness() {
	return _softness;
}

void SliderData::setSoftness(float softness) {
	_softness = softness;
}

Constraint &SliderData::create(Skeleton &skeleton) {
	return *(new (__FILE__, __LINE__) Slider(*this, skeleton));
}

Animation &SliderData::getAnimation() {
	return *_animation;
}

void SliderData::setAnimation(Animation &animation) {
	_animation = &animation;
}

bool SliderData::getAdditive() {
	return _additive;
}

void SliderData::setAdditive(bool additive) {
	_additive = additive;
}

bool SliderData::getLoop() {
	return _loop;
}

void SliderData::setLoop(bool loop) {
	_loop = loop;
}

BoneData *SliderData::getBone() {
	return _bone;
}

void SliderData::setBone(BoneData *bone) {
	_bone = bone;
}

FromProperty *SliderData::getProperty() {
	return _property;
}

void SliderData::setProperty(FromProperty *property) {
	_property = property;
}

float SliderData::getScale() {
	return _scale;
}

void SliderData::setScale(float scale) {
	_scale = scale;
}

float SliderData::getOffset() {
	return _offset;
}

void SliderData::setOffset(float offset) {
	_offset = offset;
}

float SliderData::getMax() {
	return _max;
}

void SliderData::setMax(float max) {
	_max = max;
}

bool SliderData::getLocal() {
	return _local;
}

void SliderData::setLocal(bool local) {
	_local = local;
}