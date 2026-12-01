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

#ifndef Spine_AttachmentLoaderAtlas_h
#define Spine_AttachmentLoaderAtlas_h

#include <spine/AttachmentLoader.h>
#include <spine/Array.h>
#include <spine/SpineString.h>

namespace spine {
	class Atlas;

	class AtlasRegion;

	/// An AttachmentLoader that configures attachments using texture regions from an Atlas.
	///
	/// See https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data Loading skeleton data in the
	/// Spine Runtimes Guide.
	class SP_API AttachmentLoaderAtlas : public AttachmentLoaderBase {
	public:
		explicit AttachmentLoaderAtlas(Atlas &atlas, bool allowMissingRegions = false);

		/// If true, findRegion() may return NULL and attachments without regions are loaded. If false (the default), loading fails
		/// with "Region not found in atlas" when a texture region is missing.
		bool getAllowMissingRegions() const;
		void setAllowMissingRegions(bool allowMissingRegions);

		virtual RegionAttachment *newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
													  Sequence *sequence);

		virtual MeshAttachment *newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path, Sequence *sequence);

		virtual BoundingBoxAttachment *newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name);

		virtual PathAttachment *newPathAttachment(Skin &skin, const String &placeholder, const String &name);

		virtual PointAttachment *newPointAttachment(Skin &skin, const String &placeholder, const String &name);

		virtual ClippingAttachment *newClippingAttachment(Skin &skin, const String &placeholder, const String &name);

		virtual ShapeAttachment *newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles);

		/// Compatibility overload that looks up a region by path.
		AtlasRegion *findRegion(const String &path);

	protected:
		/// Sets each Sequence region by calling findRegion() for each texture region using Sequence::getPath().
		/// @return False if a region is missing and getAllowMissingRegions() is false: the error is set.
		virtual bool findSequenceRegions(const String &name, const String &basePath, Sequence *sequence);

		/// Calls findSequenceRegions() for each style's texture paint.
		virtual bool findStyleRegions(const String &name, Array<Style *> &styles);

		/// Looks for the region with the specified path. If not found and getAllowMissingRegions() is false, sets the error and
		/// returns NULL.
		virtual AtlasRegion *findRegion(const String &name, const String &path);

	private:
		Atlas *_atlas;
		bool _allowMissingRegions;
	};
}

#endif /* Spine_AttachmentLoaderAtlas_h */
