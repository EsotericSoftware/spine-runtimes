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

#ifndef Spine_AttachmentLoader_h
#define Spine_AttachmentLoader_h

#include <spine/Array.h>
#include <spine/RTTI.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class Skin;

	class Attachment;

	class RegionAttachment;

	class MeshAttachment;

	class BoundingBoxAttachment;

	class PathAttachment;

	class PointAttachment;

	class ClippingAttachment;

	class Sequence;
	class ShapeAttachment;
	class ScissorAttachment;
	class Style;

	/// Creates attachments for SkeletonJson and SkeletonBinary.
	///
	/// A method may return NULL to decline the attachment: it is not loaded. If it returns NULL after setting an error with
	/// setError(), loading fails with that error instead. When NULL is returned, ownership of the sequence or styles passed to the
	/// method stays with the caller, which deletes them: the attachment loader must not keep or delete them. Otherwise ownership
	/// passes to the returned attachment.
	class SP_API AttachmentLoader : public SpineObject {
	public:
		AttachmentLoader();

		virtual ~AttachmentLoader();

		/// The error set by the last failed new*() call, or empty. The skeleton loaders clear it before each attachment, so only an
		/// error set during that attachment's new*() call (with NULL returned) fails loading.
		const String &getError() const;

		/// Sets the error to fail loading when a new*() method returns NULL.
		void setError(const String &error);

		void clearError();

		/// @return May be NULL to not load any attachment.
		virtual RegionAttachment *newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
													  Sequence *sequence) = 0;

		/// @return May be NULL to not load any attachment.
		virtual MeshAttachment *newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
												  Sequence *sequence) = 0;

		/// @return May be NULL to not load any attachment.
		virtual BoundingBoxAttachment *newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name) = 0;

		/// @return May be NULL to not load any attachment
		virtual PathAttachment *newPathAttachment(Skin &skin, const String &placeholder, const String &name) = 0;

		virtual PointAttachment *newPointAttachment(Skin &skin, const String &placeholder, const String &name) = 0;

		virtual ClippingAttachment *newClippingAttachment(Skin &skin, const String &placeholder, const String &name) = 0;

		/// @param styles The Sequence regions for each texture Paint may be resolved. Ownership of the styles passes to the returned
		/// shape, else the caller deletes them.
		/// @return May be NULL to not load the attachment. In that case NULL should also be returned for linked shapes.
		virtual ShapeAttachment *newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles) = 0;

		/// @return May be NULL to not load the attachment.
		virtual ScissorAttachment *newScissorAttachment(Skin &skin, const String &placeholder, const String &name) = 0;

	private:
		String _error;
	};

	/// An attachment loader that creates attachments but does not resolve texture regions.
	class SP_API AttachmentLoaderBase : public AttachmentLoader {
	public:
		AttachmentLoaderBase();

		virtual RegionAttachment *newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
													  Sequence *sequence) override;
		virtual MeshAttachment *newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
												  Sequence *sequence) override;
		virtual BoundingBoxAttachment *newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual PathAttachment *newPathAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual PointAttachment *newPointAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual ClippingAttachment *newClippingAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual ShapeAttachment *newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles) override;
		virtual ScissorAttachment *newScissorAttachment(Skin &skin, const String &placeholder, const String &name) override;
	};

	/// An attachment loader that declines all attachments.
	class SP_API AttachmentLoaderNull : public AttachmentLoader {
	public:
		AttachmentLoaderNull();

		virtual RegionAttachment *newRegionAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
													  Sequence *sequence) override;
		virtual MeshAttachment *newMeshAttachment(Skin &skin, const String &placeholder, const String &name, const String &path,
												  Sequence *sequence) override;
		virtual BoundingBoxAttachment *newBoundingBoxAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual PathAttachment *newPathAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual PointAttachment *newPointAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual ClippingAttachment *newClippingAttachment(Skin &skin, const String &placeholder, const String &name) override;
		virtual ShapeAttachment *newShapeAttachment(Skin &skin, const String &placeholder, const String &name, Array<Style *> &styles) override;
		virtual ScissorAttachment *newScissorAttachment(Skin &skin, const String &placeholder, const String &name) override;
	};
}

#endif /* Spine_AttachmentLoader_h */
