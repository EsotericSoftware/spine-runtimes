/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated April 5, 2025. Replaces all prior versions.
 *
 * Copyright (c) 2013-2025, Esoteric Software LLC
 *
 * Integration of the Spine Runtimes into software or otherwise creating
 * derivative works of the Spine Runtimes is permitted under the terms and
 * conditions of Section 2 of the Spine Editor License Agreement:
 * http://esotericsoftware.com/spine-editor-license
 *
 * Otherwise, it is permitted to integrate the Spine Runtimes into software
 * or otherwise create derivative works of the Spine Runtimes (collectively,
 * "Products"), provided that each user of the Products must obtain their own
 * Spine Editor license and redistribution of the Products in any form must
 * include this license and copyright notice.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THE SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

#include <spine/GroupPose.h>

using namespace spine;

GroupPose::GroupPose() : _color(1, 1, 1, 1), _darkColor(0, 0, 0, 0), _hasDarkColor(false), _clipThreshold(0.5f), _clipSoftness(1) {
}

GroupPose::~GroupPose() {
}

void GroupPose::set(GroupPose &pose) {
	_color.set(pose._color);
	if (_hasDarkColor) _darkColor.set(pose._darkColor);
	_clipThreshold = pose._clipThreshold;
	_clipSoftness = pose._clipSoftness;
}

Color &GroupPose::getColor() {
	return _color;
}

Color &GroupPose::getDarkColor() {
	return _darkColor;
}

bool GroupPose::hasDarkColor() {
	return _hasDarkColor;
}

void GroupPose::setHasDarkColor(bool hasDarkColor) {
	_hasDarkColor = hasDarkColor;
}

float GroupPose::getClipThreshold() {
	return _clipThreshold;
}

void GroupPose::setClipThreshold(float clipThreshold) {
	_clipThreshold = clipThreshold;
}

float GroupPose::getClipSoftness() {
	return _clipSoftness;
}

void GroupPose::setClipSoftness(float clipSoftness) {
	_clipSoftness = clipSoftness;
}
