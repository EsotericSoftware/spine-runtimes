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

#include "sequence.h"
#include <spine/spine.h>

using namespace spine;

spine_sequence spine_sequence_create(int count, bool pathSuffix) {
	return (spine_sequence) new (__FILE__, __LINE__) Sequence(count, pathSuffix);
}

spine_sequence spine_sequence_create2(spine_sequence other) {
	return (spine_sequence) new (__FILE__, __LINE__) Sequence(*((const Sequence *) other));
}

void spine_sequence_dispose(spine_sequence self) {
	delete (Sequence *) self;
}

void spine_sequence_update_1(spine_sequence self, spine_region_attachment attachment) {
	Sequence *_self = (Sequence *) self;
	_self->update(*((RegionAttachment *) attachment));
}

void spine_sequence_update_2(spine_sequence self, spine_mesh_attachment attachment) {
	Sequence *_self = (Sequence *) self;
	_self->update(*((MeshAttachment *) attachment));
}

spine_array_texture_region spine_sequence_get_regions(spine_sequence self) {
	Sequence *_self = (Sequence *) self;
	return (spine_array_texture_region) &_self->getRegions();
}

int spine_sequence_resolve_index(spine_sequence self, spine_slot_pose pose) {
	Sequence *_self = (Sequence *) self;
	return _self->resolveIndex(*((SlotPose *) pose));
}

int spine_sequence_index_at(spine_sequence self, float time, spine_sequence_mode mode, int index, float beforeTime, float delay) {
	Sequence *_self = (Sequence *) self;
	return _self->indexAt(time, (SequenceMode) mode, index, beforeTime, delay);
}

/*@null*/ spine_texture_region spine_sequence_get_region(spine_sequence self, int index) {
	Sequence *_self = (Sequence *) self;
	return (spine_texture_region) _self->getRegion(index);
}

spine_array_float spine_sequence_get_u_vs(spine_sequence self, int index) {
	Sequence *_self = (Sequence *) self;
	return (spine_array_float) &_self->getUVs(index);
}

spine_array_float spine_sequence_get_offsets(spine_sequence self, int index) {
	Sequence *_self = (Sequence *) self;
	return (spine_array_float) &_self->getOffsets(index);
}

int spine_sequence_get_start(spine_sequence self) {
	Sequence *_self = (Sequence *) self;
	return _self->getStart();
}

void spine_sequence_set_start(spine_sequence self, int start) {
	Sequence *_self = (Sequence *) self;
	_self->setStart(start);
}

int spine_sequence_get_digits(spine_sequence self) {
	Sequence *_self = (Sequence *) self;
	return _self->getDigits();
}

void spine_sequence_set_digits(spine_sequence self, int digits) {
	Sequence *_self = (Sequence *) self;
	_self->setDigits(digits);
}

int spine_sequence_get_setup_index(spine_sequence self) {
	Sequence *_self = (Sequence *) self;
	return _self->getSetupIndex();
}

void spine_sequence_set_setup_index(spine_sequence self, int setupIndex) {
	Sequence *_self = (Sequence *) self;
	_self->setSetupIndex(setupIndex);
}

bool spine_sequence_has_path_suffix(spine_sequence self) {
	Sequence *_self = (Sequence *) self;
	return _self->hasPathSuffix();
}

const char *spine_sequence_get_path(spine_sequence self, const char *basePath, int index) {
	Sequence *_self = (Sequence *) self;
	return (const char *) &_self->getPath(String(basePath), index);
}

int spine_sequence_get_id(spine_sequence self) {
	Sequence *_self = (Sequence *) self;
	return _self->getId();
}
