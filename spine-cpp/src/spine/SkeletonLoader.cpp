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

#include <spine/SkeletonLoader.h>

#include <spine/AttachmentLoader.h>
#include <spine/AttachmentLoaderAtlas.h>
#include <spine/Feather.h>
#include <spine/Paint.h>
#include <spine/ShapeAttachment.h>
#include <spine/SkeletonData.h>
#include <spine/Style.h>

#include <assert.h>

using namespace spine;

#define SHAPE_ERROR(message, value)                                                                                                                  \
	do {                                                                                                                                             \
		error = String(message).append(value);                                                                                                       \
		return false;                                                                                                                                \
	} while (0)

/// Returns the index of the first entry that isn't ascending, unique, and below the count, else -1.
static int invalidContour(Array<int> &contours, int count) {
	for (int i = 0, previous = -1, n = (int) contours.size(); i < n; i++) {
		int c = contours[i];
		if (c <= previous || c >= count) return i;
		previous = c;
	}
	return -1;
}

static bool validAnchor(int anchor, int floats, int length) {
	return anchor >= 0 && (anchor & 1) == 0 && anchor + floats <= length;
}

SkeletonLoader::SkeletonLoader(Atlas &atlas)
	: _attachmentLoader(new(__FILE__, __LINE__) AttachmentLoaderAtlas(atlas)), _scale(1), _ownsLoader(true), _versionCheck(true) {
}

SkeletonLoader::SkeletonLoader(AttachmentLoader &attachmentLoader, bool ownsLoader)
	: _attachmentLoader(&attachmentLoader), _scale(1), _ownsLoader(ownsLoader), _versionCheck(true) {
}

SkeletonLoader::~SkeletonLoader() {
	if (_ownsLoader) delete _attachmentLoader;
}

float SkeletonLoader::getScale() const {
	return _scale;
}

void SkeletonLoader::setScale(float scale) {
	assert(scale != 0);
	_scale = scale;
}

AttachmentLoader &SkeletonLoader::getAttachmentLoader() {
	return *_attachmentLoader;
}

bool SkeletonLoader::getVersionCheck() const {
	return _versionCheck;
}

void SkeletonLoader::setVersionCheck(bool versionCheck) {
	_versionCheck = versionCheck;
}

bool SkeletonLoader::checkVersion(const String &version) const {
	return !_versionCheck || version.isEmpty() || version.startsWith("5.0.");
}

bool SkeletonLoader::validateShape(ShapeAttachment *shape, SkeletonData &skeletonData, String &error) {
	String suffix = String(", shape: ").append(shape->getName());
	Array<int> &shapeContours = shape->getContours();
	int count = (int) shapeContours.size(), controlLength = shape->getControlLength(), length = (int) shape->getWorldVerticesLength();
	if (controlLength < 0 || (controlLength & 1) != 0 || controlLength > length)
		SHAPE_ERROR(String("Invalid control length: ").append(controlLength), suffix);
	for (int i = 0, previous = -1; i < count; i++) {
		int start = shapeContours[i] >> 1;
		if (start <= previous || (start & 1) != 0 || start >= controlLength)
			SHAPE_ERROR(String("Invalid contour: ").append(shapeContours[i]), suffix);
		previous = start;
	}
	Array<Style *> &styles = shape->getStyles();
	for (size_t i = 0, n = styles.size(); i < n; i++) {
		Style *style = styles[i];
		String styleSuffix = String(", style: ").append(style->getName()).append(suffix);
		if (style->hasContours()) {
			Array<int> &contours = style->getContours();
			int invalid = invalidContour(contours, count);
			if (invalid != -1) SHAPE_ERROR(String("Invalid style contour: ").append(contours[invalid]), styleSuffix);
		}
		int bone = style->getBone();
		if (bone < -1 || bone >= (int) skeletonData.getBones().size()) SHAPE_ERROR(String("Invalid style bone: ").append(bone), styleSuffix);
		Paint *gradient = style->getGradient();
		if (gradient && !validAnchor(gradient->getAnchor(), gradient->getType() == PaintType_FocalRadial ? 6 : 4, length))
			SHAPE_ERROR(String("Invalid anchor: ").append(gradient->getAnchor()), styleSuffix);
		Paint *texture = style->getTexture();
		if (texture && !validAnchor(texture->getAnchor(), 6, length))
			SHAPE_ERROR(String("Invalid anchor: ").append(texture->getAnchor()), styleSuffix);
		Feather *feather = style->getFeather();
		if (feather && !validAnchor(feather->getAnchor(), 4, length))
			SHAPE_ERROR(String("Invalid anchor: ").append(feather->getAnchor()), styleSuffix);
	}
	if (shape->getSetupBlock().size() > 32768)// Timeline property IDs keep 15 bits of block indices.
		SHAPE_ERROR(String("Style block too large: ").append((int) shape->getSetupBlock().size()), suffix);
	Array<int> &rigid = shape->getRigidContours();
	int invalid = invalidContour(rigid, count);
	if (invalid != -1) SHAPE_ERROR(String("Invalid rigid contour: ").append(rigid[invalid]), suffix);
	Array<int> &split = shape->getSplitContours();
	invalid = invalidContour(split, count);
	if (invalid != -1) SHAPE_ERROR(String("Invalid split contour: ").append(split[invalid]), suffix);
	return true;
}
