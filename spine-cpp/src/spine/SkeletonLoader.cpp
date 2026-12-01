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

#include <assert.h>

using namespace spine;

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
