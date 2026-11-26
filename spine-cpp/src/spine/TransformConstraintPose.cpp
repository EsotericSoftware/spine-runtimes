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

#include <spine/TransformConstraintPose.h>

using namespace spine;

TransformConstraintPose::TransformConstraintPose()
	: _mixRotate(0), _mixX(0), _mixY(0), _mixScaleX(0), _mixScaleY(0), _mixShearY(0), _mixDistance(0), _mixDirection(0) {
}

TransformConstraintPose::~TransformConstraintPose() {
}

void TransformConstraintPose::set(TransformConstraintPose &pose) {
	_mixRotate = pose._mixRotate;
	_mixX = pose._mixX;
	_mixY = pose._mixY;
	_mixScaleX = pose._mixScaleX;
	_mixScaleY = pose._mixScaleY;
	_mixShearY = pose._mixShearY;
	_mixDistance = pose._mixDistance;
	_mixDirection = pose._mixDirection;
}

float TransformConstraintPose::getMixRotate() {
	return _mixRotate;
}

void TransformConstraintPose::setMixRotate(float mixRotate) {
	this->_mixRotate = mixRotate;
}

float TransformConstraintPose::getMixX() {
	return _mixX;
}

void TransformConstraintPose::setMixX(float mixX) {
	this->_mixX = mixX;
}

float TransformConstraintPose::getMixY() {
	return _mixY;
}

void TransformConstraintPose::setMixY(float mixY) {
	this->_mixY = mixY;
}

float TransformConstraintPose::getMixScaleX() {
	return _mixScaleX;
}

void TransformConstraintPose::setMixScaleX(float mixScaleX) {
	this->_mixScaleX = mixScaleX;
}

float TransformConstraintPose::getMixScaleY() {
	return _mixScaleY;
}

void TransformConstraintPose::setMixScaleY(float mixScaleY) {
	this->_mixScaleY = mixScaleY;
}

float TransformConstraintPose::getMixShearY() {
	return _mixShearY;
}

void TransformConstraintPose::setMixShearY(float mixShearY) {
	this->_mixShearY = mixShearY;
}
float TransformConstraintPose::getMixDistance() {
	return _mixDistance;
}

void TransformConstraintPose::setMixDistance(float mixDistance) {
	_mixDistance = mixDistance;
}

float TransformConstraintPose::getMixDirection() {
	return _mixDirection;
}

void TransformConstraintPose::setMixDirection(float mixDirection) {
	_mixDirection = mixDirection;
}
