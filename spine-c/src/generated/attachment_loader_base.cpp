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

#include "attachment_loader_base.h"
#include <spine/spine.h>

using namespace spine;

spine_attachment_loader_base spine_attachment_loader_base_create(void) {
	return (spine_attachment_loader_base) new (__FILE__, __LINE__) AttachmentLoaderBase();
}

void spine_attachment_loader_base_dispose(spine_attachment_loader_base self) {
	delete (AttachmentLoaderBase *) self;
}

/*@null*/ spine_region_attachment spine_attachment_loader_base_new_region_attachment(spine_attachment_loader_base self, spine_skin skin,
																					 const char *placeholder, const char *name, const char *path,
																					 /*@null*/ spine_sequence sequence) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_region_attachment) _self->newRegionAttachment(*((Skin *) skin), String(placeholder), String(name), String(path),
																(Sequence *) sequence);
}

/*@null*/ spine_mesh_attachment spine_attachment_loader_base_new_mesh_attachment(spine_attachment_loader_base self, spine_skin skin,
																				 const char *placeholder, const char *name, const char *path,
																				 /*@null*/ spine_sequence sequence) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_mesh_attachment) _self->newMeshAttachment(*((Skin *) skin), String(placeholder), String(name), String(path), (Sequence *) sequence);
}

/*@null*/ spine_bounding_box_attachment spine_attachment_loader_base_new_bounding_box_attachment(spine_attachment_loader_base self, spine_skin skin,
																								 const char *placeholder, const char *name) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_bounding_box_attachment) _self->newBoundingBoxAttachment(*((Skin *) skin), String(placeholder), String(name));
}

/*@null*/ spine_path_attachment spine_attachment_loader_base_new_path_attachment(spine_attachment_loader_base self, spine_skin skin,
																				 const char *placeholder, const char *name) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_path_attachment) _self->newPathAttachment(*((Skin *) skin), String(placeholder), String(name));
}

/*@null*/ spine_point_attachment spine_attachment_loader_base_new_point_attachment(spine_attachment_loader_base self, spine_skin skin,
																				   const char *placeholder, const char *name) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_point_attachment) _self->newPointAttachment(*((Skin *) skin), String(placeholder), String(name));
}

/*@null*/ spine_clipping_attachment spine_attachment_loader_base_new_clipping_attachment(spine_attachment_loader_base self, spine_skin skin,
																						 const char *placeholder, const char *name) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_clipping_attachment) _self->newClippingAttachment(*((Skin *) skin), String(placeholder), String(name));
}

/*@null*/ spine_shape_attachment spine_attachment_loader_base_new_shape_attachment(spine_attachment_loader_base self, spine_skin skin,
																				   const char *placeholder, const char *name,
																				   spine_array_style styles) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_shape_attachment) _self->newShapeAttachment(*((Skin *) skin), String(placeholder), String(name), *((Array<Style *> *) styles));
}

/*@null*/ spine_scissor_attachment spine_attachment_loader_base_new_scissor_attachment(spine_attachment_loader_base self, spine_skin skin,
																					   const char *placeholder, const char *name) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return (spine_scissor_attachment) _self->newScissorAttachment(*((Skin *) skin), String(placeholder), String(name));
}

const char *spine_attachment_loader_base_get_error(spine_attachment_loader_base self) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	return _self->getError().buffer();
}

void spine_attachment_loader_base_set_error(spine_attachment_loader_base self, const char *error) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	_self->setError(String(error));
}

void spine_attachment_loader_base_clear_error(spine_attachment_loader_base self) {
	AttachmentLoaderBase *_self = (AttachmentLoaderBase *) self;
	_self->clearError();
}
