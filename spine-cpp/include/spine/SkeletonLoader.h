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

#ifndef Spine_SkeletonLoader_h
#define Spine_SkeletonLoader_h

#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class Atlas;
	class AttachmentLoader;
	class ShapeAttachment;
	class SkeletonData;

	/// Base class for loading skeleton data.
	class SP_API SkeletonLoader : public SpineObject {
	public:
		explicit SkeletonLoader(Atlas &atlas);
		explicit SkeletonLoader(AttachmentLoader &attachmentLoader, bool ownsLoader = false);
		virtual ~SkeletonLoader();

		float getScale() const;
		void setScale(float scale);

		AttachmentLoader &getAttachmentLoader();

		/// When true (the default), loading data exported by a Spine version whose format differs from this runtime's fails. When
		/// false, any version is loaded, which may fail or load incorrectly.
		bool getVersionCheck() const;
		void setVersionCheck(bool versionCheck);

	protected:
		/// Returns false when the version check is enabled and the data was exported by a Spine version whose format differs.
		bool checkVersion(const String &version) const;

		/// Returns false with the error when shape data is out of range: contours, control length, contour lists, style bones,
		/// anchors, or a style block over the timeline block index limit. Posing reads them unchecked.
		static bool validateShape(ShapeAttachment *shape, SkeletonData &skeletonData, String &error);

		AttachmentLoader *_attachmentLoader;
		float _scale;
		bool _ownsLoader;
		bool _versionCheck;
	};
}

#endif /* Spine_SkeletonLoader_h */
