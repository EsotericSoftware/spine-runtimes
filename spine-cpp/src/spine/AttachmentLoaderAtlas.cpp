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

#include <spine/AttachmentLoaderAtlas.h>
#include <spine/Paint.h>
#include <spine/Sequence.h>
#include <spine/ShapeAttachment.h>
#include <spine/Style.h>
#include <spine/BoundingBoxAttachment.h>
#include <spine/ClippingAttachment.h>
#include <spine/MeshAttachment.h>
#include <spine/PathAttachment.h>
#include <spine/PointAttachment.h>
#include <spine/RegionAttachment.h>
#include <spine/Skin.h>

#include <spine/Atlas.h>

using namespace spine;

AttachmentLoaderAtlas::AttachmentLoaderAtlas(Atlas &atlas, bool allowMissingRegions)
	: AttachmentLoaderBase(), _atlas(&atlas), _allowMissingRegions(allowMissingRegions) {
}

bool AttachmentLoaderAtlas::getAllowMissingRegions() const {
	return _allowMissingRegions;
}

void AttachmentLoaderAtlas::setAllowMissingRegions(bool allowMissingRegions) {
	_allowMissingRegions = allowMissingRegions;
}

bool AttachmentLoaderAtlas::findSequenceRegions(const String &name, const String &basePath, Sequence *sequence) {
	Array<TextureRegion *> &regions = sequence->getRegions();
	for (int i = 0, n = (int) regions.size(); i < n; i++) {
		String path = sequence->getPath(basePath, i);
		regions[i] = findRegion(name, path);
		if (!regions[i] && !_allowMissingRegions) return false;
	}
	return true;
}

RegionAttachment *AttachmentLoaderAtlas::newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
															 Sequence *sequence) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	if (!findSequenceRegions(name, path, sequence)) return NULL;
	return new (__FILE__, __LINE__) RegionAttachment(name, sequence);
}

MeshAttachment *AttachmentLoaderAtlas::newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
														 Sequence *sequence) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	if (!findSequenceRegions(name, path, sequence)) return NULL;
	return new (__FILE__, __LINE__) MeshAttachment(name, sequence);
}

BoundingBoxAttachment *AttachmentLoaderAtlas::newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) BoundingBoxAttachment(name);
}

PathAttachment *AttachmentLoaderAtlas::newPathAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) PathAttachment(name);
}

PointAttachment *AttachmentLoaderAtlas::newPointAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) PointAttachment(name);
}

ClippingAttachment *AttachmentLoaderAtlas::newClippingAttachment(Skin &skin, const String &placeholder, const String &name) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	return new (__FILE__, __LINE__) ClippingAttachment(name);
}

bool AttachmentLoaderAtlas::findStyleRegions(const String &name, Array<Style *> &styles) {
	for (size_t i = 0, n = styles.size(); i < n; i++) {
		Paint *texture = styles[i]->getTexture();
		if (texture != NULL && !findSequenceRegions(name, texture->getPath(), texture->getSequence())) return false;
	}
	return true;
}

ShapeAttachment *AttachmentLoaderAtlas::newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles) {
	SP_UNUSED(skin);
	SP_UNUSED(placeholder);
	if (!findStyleRegions(name, styles)) return NULL;
	return new (__FILE__, __LINE__) ShapeAttachment(name, styles);
}

AtlasRegion *AttachmentLoaderAtlas::findRegion(const String &path) {
	return _atlas->findRegion(path);
}

AtlasRegion *AttachmentLoaderAtlas::findRegion(const String &name, const String &path) {
	AtlasRegion *region = _atlas->findRegion(path);
	if (!region && !_allowMissingRegions)
		setError(String("Region not found in atlas: ").append(path).append(" (attachment: ").append(name).append(")"));
	return region;
}
