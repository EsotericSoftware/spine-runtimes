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

#ifndef Spine_LinkedMesh_h
#define Spine_LinkedMesh_h

#include <spine/SpineObject.h>
#include <spine/SpineString.h>

namespace spine {
	class MeshAttachment;
	class ShapeAttachment;

	class SP_API LinkedMesh : public SpineObject {
		friend class SkeletonBinary;

		friend class SkeletonJson;

	public:
		LinkedMesh(MeshAttachment &mesh, const int skinIndex, size_t slotIndex, size_t sourceIndex, const String &source, bool inheritTimelines);

		LinkedMesh(MeshAttachment &mesh, const String &skin, size_t slotIndex, size_t sourceIndex, const String &source, bool inheritTimelines);

	private:
		MeshAttachment *_mesh;
		int _skinIndex;
		String _skin;
		size_t _slotIndex;
		size_t _sourceIndex;
		String _source;
		bool _inheritTimelines;
	};

	class SP_API LinkedShape : public SpineObject {
		friend class SkeletonBinary;
		friend class SkeletonJson;

	public:
		LinkedShape(ShapeAttachment &shape, int skinIndex, int slotIndex, int sourceIndex, const String &source, bool inheritTimelines)
			: _shape(&shape), _skinIndex(skinIndex), _skin(""), _slotIndex(slotIndex), _sourceIndex(sourceIndex), _source(source),
			  _inheritTimelines(inheritTimelines) {
		}

		LinkedShape(ShapeAttachment &shape, const String &skin, int slotIndex, int sourceIndex, const String &source, bool inheritTimelines)
			: _shape(&shape), _skinIndex(-1), _skin(skin), _slotIndex(slotIndex), _sourceIndex(sourceIndex), _source(source),
			  _inheritTimelines(inheritTimelines) {
		}

	private:
		ShapeAttachment *_shape;
		int _skinIndex;
		String _skin;
		int _slotIndex;
		int _sourceIndex;
		String _source;
		bool _inheritTimelines;
	};
}

#endif /* Spine_LinkedMesh_h */
