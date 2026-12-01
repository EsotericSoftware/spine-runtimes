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

#include <spine/AttachmentLoader.h>
#include <spine/ShapeAttachment.h>
#include <spine/ScissorAttachment.h>
#include <spine/Style.h>

#include <spine/BoundingBoxAttachment.h>
#include <spine/ClippingAttachment.h>
#include <spine/MeshAttachment.h>
#include <spine/PathAttachment.h>
#include <spine/PointAttachment.h>
#include <spine/RegionAttachment.h>

using namespace spine;

AttachmentLoader::AttachmentLoader() {
}

AttachmentLoader::~AttachmentLoader() {
}

const String &AttachmentLoader::getError() const {
	return _error;
}

void AttachmentLoader::setError(const String &error) {
	_error = error;
}

void AttachmentLoader::clearError() {
	_error = "";
}

AttachmentLoaderBase::AttachmentLoaderBase() {
}

AttachmentLoaderNull::AttachmentLoaderNull() {
}

RegionAttachment *AttachmentLoaderBase::newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
															Sequence *sequence) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(path);
	return new (__FILE__, __LINE__) RegionAttachment(name, sequence);
}

MeshAttachment *AttachmentLoaderBase::newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
														Sequence *sequence) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(path);
	return new (__FILE__, __LINE__) MeshAttachment(name, sequence);
}

BoundingBoxAttachment *AttachmentLoaderBase::newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) BoundingBoxAttachment(name);
}

PathAttachment *AttachmentLoaderBase::newPathAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) PathAttachment(name);
}

PointAttachment *AttachmentLoaderBase::newPointAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) PointAttachment(name);
}

ClippingAttachment *AttachmentLoaderBase::newClippingAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) ClippingAttachment(name);
}

RegionAttachment *AttachmentLoaderNull::newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
															Sequence *sequence) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	SP_UNUSED(path);
	SP_UNUSED(sequence);
	return NULL;
}

MeshAttachment *AttachmentLoaderNull::newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
														Sequence *sequence) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	SP_UNUSED(path);
	SP_UNUSED(sequence);
	return NULL;
}

BoundingBoxAttachment *AttachmentLoaderNull::newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	return NULL;
}

PathAttachment *AttachmentLoaderNull::newPathAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	return NULL;
}

PointAttachment *AttachmentLoaderNull::newPointAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	return NULL;
}

ClippingAttachment *AttachmentLoaderNull::newClippingAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	return NULL;
}

ShapeAttachment *AttachmentLoaderBase::newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) ShapeAttachment(name, styles);
}

ScissorAttachment *AttachmentLoaderBase::newScissorAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) ScissorAttachment(name);
}

ShapeAttachment *AttachmentLoaderNull::newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	SP_UNUSED(styles);
	return NULL;
}

ScissorAttachment *AttachmentLoaderNull::newScissorAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	SP_UNUSED(name);
	return NULL;
}
