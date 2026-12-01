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

#include "skeleton_binary.h"
#include <spine/spine.h>

using namespace spine;

spine_skeleton_binary spine_skeleton_binary_create(spine_atlas atlas) {
	return (spine_skeleton_binary) new (__FILE__, __LINE__) SkeletonBinary(*((Atlas *) atlas));
}

spine_skeleton_binary spine_skeleton_binary_create2(spine_attachment_loader attachmentLoader, bool ownsLoader) {
	return (spine_skeleton_binary) new (__FILE__, __LINE__) SkeletonBinary(*((AttachmentLoader *) attachmentLoader), ownsLoader);
}

void spine_skeleton_binary_dispose(spine_skeleton_binary self) {
	delete (SkeletonBinary *) self;
}

/*@null*/ spine_skeleton_data spine_skeleton_binary_read_skeleton_data(spine_skeleton_binary self, /*@null*/ const unsigned char *binary,
																	   int length) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	return (spine_skeleton_data) _self->readSkeletonData(binary, length);
}

/*@null*/ spine_skeleton_data spine_skeleton_binary_read_skeleton_data_file(spine_skeleton_binary self, const char *path) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	return (spine_skeleton_data) _self->readSkeletonDataFile(String(path));
}

const char *spine_skeleton_binary_get_error(spine_skeleton_binary self) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	return _self->getError().buffer();
}

float spine_skeleton_binary_get_scale(spine_skeleton_binary self) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	return _self->getScale();
}

void spine_skeleton_binary_set_scale(spine_skeleton_binary self, float scale) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	_self->setScale(scale);
}

spine_attachment_loader spine_skeleton_binary_get_attachment_loader(spine_skeleton_binary self) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	return (spine_attachment_loader) &_self->getAttachmentLoader();
}

bool spine_skeleton_binary_get_version_check(spine_skeleton_binary self) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	return _self->getVersionCheck();
}

void spine_skeleton_binary_set_version_check(spine_skeleton_binary self, bool versionCheck) {
	SkeletonBinary *_self = (SkeletonBinary *) self;
	_self->setVersionCheck(versionCheck);
}
