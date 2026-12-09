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

#include "casts.h"
#include <spine/spine.h>

using namespace spine;

// Upcast function implementations
spine_curve_timeline1 spine_alpha_timeline_cast_to_curve_timeline1(spine_alpha_timeline obj) {
	AlphaTimeline *derived = (AlphaTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_alpha_timeline_cast_to_curve_timeline(spine_alpha_timeline obj) {
	AlphaTimeline *derived = (AlphaTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_alpha_timeline_cast_to_timeline(spine_alpha_timeline obj) {
	AlphaTimeline *derived = (AlphaTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_texture_region spine_atlas_region_cast_to_texture_region(spine_atlas_region obj) {
	AtlasRegion *derived = (AtlasRegion *) obj;
	TextureRegion *base = static_cast<TextureRegion *>(derived);
	return (spine_texture_region) base;
}

spine_attachment_loader_base spine_attachment_loader_atlas_cast_to_attachment_loader_base(spine_attachment_loader_atlas obj) {
	AttachmentLoaderAtlas *derived = (AttachmentLoaderAtlas *) obj;
	AttachmentLoaderBase *base = static_cast<AttachmentLoaderBase *>(derived);
	return (spine_attachment_loader_base) base;
}

spine_attachment_loader spine_attachment_loader_atlas_cast_to_attachment_loader(spine_attachment_loader_atlas obj) {
	AttachmentLoaderAtlas *derived = (AttachmentLoaderAtlas *) obj;
	AttachmentLoader *base = static_cast<AttachmentLoader *>(derived);
	return (spine_attachment_loader) base;
}

spine_attachment_loader spine_attachment_loader_base_cast_to_attachment_loader(spine_attachment_loader_base obj) {
	AttachmentLoaderBase *derived = (AttachmentLoaderBase *) obj;
	AttachmentLoader *base = static_cast<AttachmentLoader *>(derived);
	return (spine_attachment_loader) base;
}

spine_attachment_loader spine_attachment_loader_null_cast_to_attachment_loader(spine_attachment_loader_null obj) {
	AttachmentLoaderNull *derived = (AttachmentLoaderNull *) obj;
	AttachmentLoader *base = static_cast<AttachmentLoader *>(derived);
	return (spine_attachment_loader) base;
}

spine_timeline spine_attachment_timeline_cast_to_timeline(spine_attachment_timeline obj) {
	AttachmentTimeline *derived = (AttachmentTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_attachment_timeline_cast_to_slot_timeline(spine_attachment_timeline obj) {
	AttachmentTimeline *derived = (AttachmentTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_curve_timeline spine_blend_timeline_cast_to_curve_timeline(spine_blend_timeline obj) {
	BlendTimeline *derived = (BlendTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_blend_timeline_cast_to_timeline(spine_blend_timeline obj) {
	BlendTimeline *derived = (BlendTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_posed spine_bone_cast_to_posed(spine_bone obj) {
	Bone *derived = (Bone *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_bone_cast_to_posed_active(spine_bone obj) {
	Bone *derived = (Bone *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_posed_data spine_bone_data_cast_to_posed_data(spine_bone_data obj) {
	BoneData *derived = (BoneData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_bone_local spine_bone_pose_cast_to_bone_local(spine_bone_pose obj) {
	BonePose *derived = (BonePose *) obj;
	BoneLocal *base = static_cast<BoneLocal *>(derived);
	return (spine_bone_local) base;
}

spine_curve_timeline1 spine_bone_timeline1_cast_to_curve_timeline1(spine_bone_timeline1 obj) {
	BoneTimeline1 *derived = (BoneTimeline1 *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_bone_timeline1_cast_to_curve_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *derived = (BoneTimeline1 *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_bone_timeline1_cast_to_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *derived = (BoneTimeline1 *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_bone_timeline1_cast_to_bone_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *derived = (BoneTimeline1 *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_curve_timeline spine_bone_timeline2_cast_to_curve_timeline(spine_bone_timeline2 obj) {
	BoneTimeline2 *derived = (BoneTimeline2 *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_bone_timeline2_cast_to_timeline(spine_bone_timeline2 obj) {
	BoneTimeline2 *derived = (BoneTimeline2 *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_bone_timeline2_cast_to_bone_timeline(spine_bone_timeline2 obj) {
	BoneTimeline2 *derived = (BoneTimeline2 *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_vertex_attachment spine_bounding_box_attachment_cast_to_vertex_attachment(spine_bounding_box_attachment obj) {
	BoundingBoxAttachment *derived = (BoundingBoxAttachment *) obj;
	VertexAttachment *base = static_cast<VertexAttachment *>(derived);
	return (spine_vertex_attachment) base;
}

spine_attachment spine_bounding_box_attachment_cast_to_attachment(spine_bounding_box_attachment obj) {
	BoundingBoxAttachment *derived = (BoundingBoxAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_vertex_attachment spine_clipping_attachment_cast_to_vertex_attachment(spine_clipping_attachment obj) {
	ClippingAttachment *derived = (ClippingAttachment *) obj;
	VertexAttachment *base = static_cast<VertexAttachment *>(derived);
	return (spine_vertex_attachment) base;
}

spine_attachment spine_clipping_attachment_cast_to_attachment(spine_clipping_attachment obj) {
	ClippingAttachment *derived = (ClippingAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_curve_timeline1 spine_constraint_timeline1_cast_to_curve_timeline1(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *derived = (ConstraintTimeline1 *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_constraint_timeline1_cast_to_curve_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *derived = (ConstraintTimeline1 *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_constraint_timeline1_cast_to_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *derived = (ConstraintTimeline1 *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_constraint_timeline1_cast_to_constraint_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *derived = (ConstraintTimeline1 *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_timeline spine_curve_timeline_cast_to_timeline(spine_curve_timeline obj) {
	CurveTimeline *derived = (CurveTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_curve_timeline spine_curve_timeline1_cast_to_curve_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *derived = (CurveTimeline1 *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_curve_timeline1_cast_to_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *derived = (CurveTimeline1 *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_percent_timeline spine_deform_timeline_cast_to_percent_timeline(spine_deform_timeline obj) {
	DeformTimeline *derived = (DeformTimeline *) obj;
	PercentTimeline *base = static_cast<PercentTimeline *>(derived);
	return (spine_percent_timeline) base;
}

spine_curve_timeline spine_deform_timeline_cast_to_curve_timeline(spine_deform_timeline obj) {
	DeformTimeline *derived = (DeformTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_deform_timeline_cast_to_timeline(spine_deform_timeline obj) {
	DeformTimeline *derived = (DeformTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_deform_timeline_cast_to_slot_timeline(spine_deform_timeline obj) {
	DeformTimeline *derived = (DeformTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_timeline spine_draw_order_folder_timeline_cast_to_timeline(spine_draw_order_folder_timeline obj) {
	DrawOrderFolderTimeline *derived = (DrawOrderFolderTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_timeline spine_draw_order_timeline_cast_to_timeline(spine_draw_order_timeline obj) {
	DrawOrderTimeline *derived = (DrawOrderTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_timeline spine_event_timeline_cast_to_timeline(spine_event_timeline obj) {
	EventTimeline *derived = (EventTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_style spine_fill_cast_to_style(spine_fill obj) {
	Fill *derived = (Fill *) obj;
	Style *base = static_cast<Style *>(derived);
	return (spine_style) base;
}

spine_from_property spine_from_direction_cast_to_from_property(spine_from_direction obj) {
	FromDirection *derived = (FromDirection *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_distance_cast_to_from_property(spine_from_distance obj) {
	FromDistance *derived = (FromDistance *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_rotate_cast_to_from_property(spine_from_rotate obj) {
	FromRotate *derived = (FromRotate *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_scale_x_cast_to_from_property(spine_from_scale_x obj) {
	FromScaleX *derived = (FromScaleX *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_scale_y_cast_to_from_property(spine_from_scale_y obj) {
	FromScaleY *derived = (FromScaleY *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_shear_y_cast_to_from_property(spine_from_shear_y obj) {
	FromShearY *derived = (FromShearY *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_x_cast_to_from_property(spine_from_x obj) {
	FromX *derived = (FromX *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_from_property spine_from_y_cast_to_from_property(spine_from_y obj) {
	FromY *derived = (FromY *) obj;
	FromProperty *base = static_cast<FromProperty *>(derived);
	return (spine_from_property) base;
}

spine_posed spine_group_cast_to_posed(spine_group obj) {
	Group *derived = (Group *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_alpha_timeline spine_group_alpha_timeline_cast_to_alpha_timeline(spine_group_alpha_timeline obj) {
	GroupAlphaTimeline *derived = (GroupAlphaTimeline *) obj;
	AlphaTimeline *base = static_cast<AlphaTimeline *>(derived);
	return (spine_alpha_timeline) base;
}

spine_curve_timeline1 spine_group_alpha_timeline_cast_to_curve_timeline1(spine_group_alpha_timeline obj) {
	GroupAlphaTimeline *derived = (GroupAlphaTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_group_alpha_timeline_cast_to_curve_timeline(spine_group_alpha_timeline obj) {
	GroupAlphaTimeline *derived = (GroupAlphaTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_alpha_timeline_cast_to_timeline(spine_group_alpha_timeline obj) {
	GroupAlphaTimeline *derived = (GroupAlphaTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_alpha_timeline_cast_to_group_timeline(spine_group_alpha_timeline obj) {
	GroupAlphaTimeline *derived = (GroupAlphaTimeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_blend_timeline spine_group_blend_timeline_cast_to_blend_timeline(spine_group_blend_timeline obj) {
	GroupBlendTimeline *derived = (GroupBlendTimeline *) obj;
	BlendTimeline *base = static_cast<BlendTimeline *>(derived);
	return (spine_blend_timeline) base;
}

spine_curve_timeline spine_group_blend_timeline_cast_to_curve_timeline(spine_group_blend_timeline obj) {
	GroupBlendTimeline *derived = (GroupBlendTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_blend_timeline_cast_to_timeline(spine_group_blend_timeline obj) {
	GroupBlendTimeline *derived = (GroupBlendTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_blend_timeline_cast_to_group_timeline(spine_group_blend_timeline obj) {
	GroupBlendTimeline *derived = (GroupBlendTimeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_curve_timeline spine_group_clip_timeline_cast_to_curve_timeline(spine_group_clip_timeline obj) {
	GroupClipTimeline *derived = (GroupClipTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_clip_timeline_cast_to_timeline(spine_group_clip_timeline obj) {
	GroupClipTimeline *derived = (GroupClipTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_clip_timeline_cast_to_group_timeline(spine_group_clip_timeline obj) {
	GroupClipTimeline *derived = (GroupClipTimeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_posed_data spine_group_data_cast_to_posed_data(spine_group_data obj) {
	GroupData *derived = (GroupData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_blend_pose spine_group_pose_cast_to_blend_pose(spine_group_pose obj) {
	GroupPose *derived = (GroupPose *) obj;
	BlendPose *base = static_cast<BlendPose *>(derived);
	return (spine_blend_pose) base;
}

spine_rgb2_timeline spine_group_rgb2_timeline_cast_to_rgb2_timeline(spine_group_rgb2_timeline obj) {
	GroupRGB2Timeline *derived = (GroupRGB2Timeline *) obj;
	RGB2Timeline *base = static_cast<RGB2Timeline *>(derived);
	return (spine_rgb2_timeline) base;
}

spine_curve_timeline spine_group_rgb2_timeline_cast_to_curve_timeline(spine_group_rgb2_timeline obj) {
	GroupRGB2Timeline *derived = (GroupRGB2Timeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_rgb2_timeline_cast_to_timeline(spine_group_rgb2_timeline obj) {
	GroupRGB2Timeline *derived = (GroupRGB2Timeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_rgb2_timeline_cast_to_group_timeline(spine_group_rgb2_timeline obj) {
	GroupRGB2Timeline *derived = (GroupRGB2Timeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_rgba2_timeline spine_group_rgba2_timeline_cast_to_rgba2_timeline(spine_group_rgba2_timeline obj) {
	GroupRGBA2Timeline *derived = (GroupRGBA2Timeline *) obj;
	RGBA2Timeline *base = static_cast<RGBA2Timeline *>(derived);
	return (spine_rgba2_timeline) base;
}

spine_curve_timeline spine_group_rgba2_timeline_cast_to_curve_timeline(spine_group_rgba2_timeline obj) {
	GroupRGBA2Timeline *derived = (GroupRGBA2Timeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_rgba2_timeline_cast_to_timeline(spine_group_rgba2_timeline obj) {
	GroupRGBA2Timeline *derived = (GroupRGBA2Timeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_rgba2_timeline_cast_to_group_timeline(spine_group_rgba2_timeline obj) {
	GroupRGBA2Timeline *derived = (GroupRGBA2Timeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_rgba_timeline spine_group_rgba_timeline_cast_to_rgba_timeline(spine_group_rgba_timeline obj) {
	GroupRGBATimeline *derived = (GroupRGBATimeline *) obj;
	RGBATimeline *base = static_cast<RGBATimeline *>(derived);
	return (spine_rgba_timeline) base;
}

spine_curve_timeline spine_group_rgba_timeline_cast_to_curve_timeline(spine_group_rgba_timeline obj) {
	GroupRGBATimeline *derived = (GroupRGBATimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_rgba_timeline_cast_to_timeline(spine_group_rgba_timeline obj) {
	GroupRGBATimeline *derived = (GroupRGBATimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_rgba_timeline_cast_to_group_timeline(spine_group_rgba_timeline obj) {
	GroupRGBATimeline *derived = (GroupRGBATimeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_rgb_timeline spine_group_rgb_timeline_cast_to_rgb_timeline(spine_group_rgb_timeline obj) {
	GroupRGBTimeline *derived = (GroupRGBTimeline *) obj;
	RGBTimeline *base = static_cast<RGBTimeline *>(derived);
	return (spine_rgb_timeline) base;
}

spine_curve_timeline spine_group_rgb_timeline_cast_to_curve_timeline(spine_group_rgb_timeline obj) {
	GroupRGBTimeline *derived = (GroupRGBTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_group_rgb_timeline_cast_to_timeline(spine_group_rgb_timeline obj) {
	GroupRGBTimeline *derived = (GroupRGBTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_group_timeline spine_group_rgb_timeline_cast_to_group_timeline(spine_group_rgb_timeline obj) {
	GroupRGBTimeline *derived = (GroupRGBTimeline *) obj;
	GroupTimeline *base = static_cast<GroupTimeline *>(derived);
	return (spine_group_timeline) base;
}

spine_ik_constraint_base spine_ik_constraint_cast_to_ik_constraint_base(spine_ik_constraint obj) {
	IkConstraint *derived = (IkConstraint *) obj;
	IkConstraintBase *base = static_cast<IkConstraintBase *>(derived);
	return (spine_ik_constraint_base) base;
}

spine_posed spine_ik_constraint_cast_to_posed(spine_ik_constraint obj) {
	IkConstraint *derived = (IkConstraint *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_ik_constraint_cast_to_posed_active(spine_ik_constraint obj) {
	IkConstraint *derived = (IkConstraint *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_ik_constraint_cast_to_constraint(spine_ik_constraint obj) {
	IkConstraint *derived = (IkConstraint *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed spine_ik_constraint_base_cast_to_posed(spine_ik_constraint_base obj) {
	IkConstraintBase *derived = (IkConstraintBase *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_ik_constraint_base_cast_to_posed_active(spine_ik_constraint_base obj) {
	IkConstraintBase *derived = (IkConstraintBase *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_ik_constraint_base_cast_to_constraint(spine_ik_constraint_base obj) {
	IkConstraintBase *derived = (IkConstraintBase *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed_data spine_ik_constraint_data_cast_to_posed_data(spine_ik_constraint_data obj) {
	IkConstraintData *derived = (IkConstraintData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_constraint_data spine_ik_constraint_data_cast_to_constraint_data(spine_ik_constraint_data obj) {
	IkConstraintData *derived = (IkConstraintData *) obj;
	ConstraintData *base = static_cast<ConstraintData *>(derived);
	return (spine_constraint_data) base;
}

spine_curve_timeline spine_ik_constraint_timeline_cast_to_curve_timeline(spine_ik_constraint_timeline obj) {
	IkConstraintTimeline *derived = (IkConstraintTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_ik_constraint_timeline_cast_to_timeline(spine_ik_constraint_timeline obj) {
	IkConstraintTimeline *derived = (IkConstraintTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_ik_constraint_timeline_cast_to_constraint_timeline(spine_ik_constraint_timeline obj) {
	IkConstraintTimeline *derived = (IkConstraintTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_timeline spine_inherit_timeline_cast_to_timeline(spine_inherit_timeline obj) {
	InheritTimeline *derived = (InheritTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_inherit_timeline_cast_to_bone_timeline(spine_inherit_timeline obj) {
	InheritTimeline *derived = (InheritTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_vertex_attachment spine_mesh_attachment_cast_to_vertex_attachment(spine_mesh_attachment obj) {
	MeshAttachment *derived = (MeshAttachment *) obj;
	VertexAttachment *base = static_cast<VertexAttachment *>(derived);
	return (spine_vertex_attachment) base;
}

spine_attachment spine_mesh_attachment_cast_to_attachment(spine_mesh_attachment obj) {
	MeshAttachment *derived = (MeshAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_vertex_attachment spine_path_attachment_cast_to_vertex_attachment(spine_path_attachment obj) {
	PathAttachment *derived = (PathAttachment *) obj;
	VertexAttachment *base = static_cast<VertexAttachment *>(derived);
	return (spine_vertex_attachment) base;
}

spine_attachment spine_path_attachment_cast_to_attachment(spine_path_attachment obj) {
	PathAttachment *derived = (PathAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_path_constraint_base spine_path_constraint_cast_to_path_constraint_base(spine_path_constraint obj) {
	PathConstraint *derived = (PathConstraint *) obj;
	PathConstraintBase *base = static_cast<PathConstraintBase *>(derived);
	return (spine_path_constraint_base) base;
}

spine_posed spine_path_constraint_cast_to_posed(spine_path_constraint obj) {
	PathConstraint *derived = (PathConstraint *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_path_constraint_cast_to_posed_active(spine_path_constraint obj) {
	PathConstraint *derived = (PathConstraint *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_path_constraint_cast_to_constraint(spine_path_constraint obj) {
	PathConstraint *derived = (PathConstraint *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed spine_path_constraint_base_cast_to_posed(spine_path_constraint_base obj) {
	PathConstraintBase *derived = (PathConstraintBase *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_path_constraint_base_cast_to_posed_active(spine_path_constraint_base obj) {
	PathConstraintBase *derived = (PathConstraintBase *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_path_constraint_base_cast_to_constraint(spine_path_constraint_base obj) {
	PathConstraintBase *derived = (PathConstraintBase *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed_data spine_path_constraint_data_cast_to_posed_data(spine_path_constraint_data obj) {
	PathConstraintData *derived = (PathConstraintData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_constraint_data spine_path_constraint_data_cast_to_constraint_data(spine_path_constraint_data obj) {
	PathConstraintData *derived = (PathConstraintData *) obj;
	ConstraintData *base = static_cast<ConstraintData *>(derived);
	return (spine_constraint_data) base;
}

spine_curve_timeline spine_path_constraint_mix_timeline_cast_to_curve_timeline(spine_path_constraint_mix_timeline obj) {
	PathConstraintMixTimeline *derived = (PathConstraintMixTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_path_constraint_mix_timeline_cast_to_timeline(spine_path_constraint_mix_timeline obj) {
	PathConstraintMixTimeline *derived = (PathConstraintMixTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_path_constraint_mix_timeline_cast_to_constraint_timeline(spine_path_constraint_mix_timeline obj) {
	PathConstraintMixTimeline *derived = (PathConstraintMixTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_constraint_timeline1 spine_path_constraint_position_timeline_cast_to_constraint_timeline1(spine_path_constraint_position_timeline obj) {
	PathConstraintPositionTimeline *derived = (PathConstraintPositionTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_path_constraint_position_timeline_cast_to_curve_timeline1(spine_path_constraint_position_timeline obj) {
	PathConstraintPositionTimeline *derived = (PathConstraintPositionTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_path_constraint_position_timeline_cast_to_curve_timeline(spine_path_constraint_position_timeline obj) {
	PathConstraintPositionTimeline *derived = (PathConstraintPositionTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_path_constraint_position_timeline_cast_to_timeline(spine_path_constraint_position_timeline obj) {
	PathConstraintPositionTimeline *derived = (PathConstraintPositionTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_path_constraint_position_timeline_cast_to_constraint_timeline(spine_path_constraint_position_timeline obj) {
	PathConstraintPositionTimeline *derived = (PathConstraintPositionTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_constraint_timeline1 spine_path_constraint_spacing_timeline_cast_to_constraint_timeline1(spine_path_constraint_spacing_timeline obj) {
	PathConstraintSpacingTimeline *derived = (PathConstraintSpacingTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_path_constraint_spacing_timeline_cast_to_curve_timeline1(spine_path_constraint_spacing_timeline obj) {
	PathConstraintSpacingTimeline *derived = (PathConstraintSpacingTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_path_constraint_spacing_timeline_cast_to_curve_timeline(spine_path_constraint_spacing_timeline obj) {
	PathConstraintSpacingTimeline *derived = (PathConstraintSpacingTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_path_constraint_spacing_timeline_cast_to_timeline(spine_path_constraint_spacing_timeline obj) {
	PathConstraintSpacingTimeline *derived = (PathConstraintSpacingTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_path_constraint_spacing_timeline_cast_to_constraint_timeline(spine_path_constraint_spacing_timeline obj) {
	PathConstraintSpacingTimeline *derived = (PathConstraintSpacingTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_curve_timeline spine_percent_timeline_cast_to_curve_timeline(spine_percent_timeline obj) {
	PercentTimeline *derived = (PercentTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_percent_timeline_cast_to_timeline(spine_percent_timeline obj) {
	PercentTimeline *derived = (PercentTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_physics_constraint_base spine_physics_constraint_cast_to_physics_constraint_base(spine_physics_constraint obj) {
	PhysicsConstraint *derived = (PhysicsConstraint *) obj;
	PhysicsConstraintBase *base = static_cast<PhysicsConstraintBase *>(derived);
	return (spine_physics_constraint_base) base;
}

spine_posed spine_physics_constraint_cast_to_posed(spine_physics_constraint obj) {
	PhysicsConstraint *derived = (PhysicsConstraint *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_physics_constraint_cast_to_posed_active(spine_physics_constraint obj) {
	PhysicsConstraint *derived = (PhysicsConstraint *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_physics_constraint_cast_to_constraint(spine_physics_constraint obj) {
	PhysicsConstraint *derived = (PhysicsConstraint *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed spine_physics_constraint_base_cast_to_posed(spine_physics_constraint_base obj) {
	PhysicsConstraintBase *derived = (PhysicsConstraintBase *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_physics_constraint_base_cast_to_posed_active(spine_physics_constraint_base obj) {
	PhysicsConstraintBase *derived = (PhysicsConstraintBase *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_physics_constraint_base_cast_to_constraint(spine_physics_constraint_base obj) {
	PhysicsConstraintBase *derived = (PhysicsConstraintBase *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_physics_constraint_timeline spine_physics_constraint_damping_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_damping_timeline obj) {
	PhysicsConstraintDampingTimeline *derived = (PhysicsConstraintDampingTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_damping_timeline_cast_to_constraint_timeline1(spine_physics_constraint_damping_timeline obj) {
	PhysicsConstraintDampingTimeline *derived = (PhysicsConstraintDampingTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_damping_timeline_cast_to_curve_timeline1(spine_physics_constraint_damping_timeline obj) {
	PhysicsConstraintDampingTimeline *derived = (PhysicsConstraintDampingTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_damping_timeline_cast_to_curve_timeline(spine_physics_constraint_damping_timeline obj) {
	PhysicsConstraintDampingTimeline *derived = (PhysicsConstraintDampingTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_damping_timeline_cast_to_timeline(spine_physics_constraint_damping_timeline obj) {
	PhysicsConstraintDampingTimeline *derived = (PhysicsConstraintDampingTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_damping_timeline_cast_to_constraint_timeline(spine_physics_constraint_damping_timeline obj) {
	PhysicsConstraintDampingTimeline *derived = (PhysicsConstraintDampingTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_posed_data spine_physics_constraint_data_cast_to_posed_data(spine_physics_constraint_data obj) {
	PhysicsConstraintData *derived = (PhysicsConstraintData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_constraint_data spine_physics_constraint_data_cast_to_constraint_data(spine_physics_constraint_data obj) {
	PhysicsConstraintData *derived = (PhysicsConstraintData *) obj;
	ConstraintData *base = static_cast<ConstraintData *>(derived);
	return (spine_constraint_data) base;
}

spine_physics_constraint_timeline spine_physics_constraint_gravity_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_gravity_timeline obj) {
	PhysicsConstraintGravityTimeline *derived = (PhysicsConstraintGravityTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_gravity_timeline_cast_to_constraint_timeline1(spine_physics_constraint_gravity_timeline obj) {
	PhysicsConstraintGravityTimeline *derived = (PhysicsConstraintGravityTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_gravity_timeline_cast_to_curve_timeline1(spine_physics_constraint_gravity_timeline obj) {
	PhysicsConstraintGravityTimeline *derived = (PhysicsConstraintGravityTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_gravity_timeline_cast_to_curve_timeline(spine_physics_constraint_gravity_timeline obj) {
	PhysicsConstraintGravityTimeline *derived = (PhysicsConstraintGravityTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_gravity_timeline_cast_to_timeline(spine_physics_constraint_gravity_timeline obj) {
	PhysicsConstraintGravityTimeline *derived = (PhysicsConstraintGravityTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_gravity_timeline_cast_to_constraint_timeline(spine_physics_constraint_gravity_timeline obj) {
	PhysicsConstraintGravityTimeline *derived = (PhysicsConstraintGravityTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_physics_constraint_timeline spine_physics_constraint_inertia_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_inertia_timeline obj) {
	PhysicsConstraintInertiaTimeline *derived = (PhysicsConstraintInertiaTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_inertia_timeline_cast_to_constraint_timeline1(spine_physics_constraint_inertia_timeline obj) {
	PhysicsConstraintInertiaTimeline *derived = (PhysicsConstraintInertiaTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_inertia_timeline_cast_to_curve_timeline1(spine_physics_constraint_inertia_timeline obj) {
	PhysicsConstraintInertiaTimeline *derived = (PhysicsConstraintInertiaTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_inertia_timeline_cast_to_curve_timeline(spine_physics_constraint_inertia_timeline obj) {
	PhysicsConstraintInertiaTimeline *derived = (PhysicsConstraintInertiaTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_inertia_timeline_cast_to_timeline(spine_physics_constraint_inertia_timeline obj) {
	PhysicsConstraintInertiaTimeline *derived = (PhysicsConstraintInertiaTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_inertia_timeline_cast_to_constraint_timeline(spine_physics_constraint_inertia_timeline obj) {
	PhysicsConstraintInertiaTimeline *derived = (PhysicsConstraintInertiaTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_physics_constraint_timeline spine_physics_constraint_mass_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_mass_timeline obj) {
	PhysicsConstraintMassTimeline *derived = (PhysicsConstraintMassTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_mass_timeline_cast_to_constraint_timeline1(spine_physics_constraint_mass_timeline obj) {
	PhysicsConstraintMassTimeline *derived = (PhysicsConstraintMassTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_mass_timeline_cast_to_curve_timeline1(spine_physics_constraint_mass_timeline obj) {
	PhysicsConstraintMassTimeline *derived = (PhysicsConstraintMassTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_mass_timeline_cast_to_curve_timeline(spine_physics_constraint_mass_timeline obj) {
	PhysicsConstraintMassTimeline *derived = (PhysicsConstraintMassTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_mass_timeline_cast_to_timeline(spine_physics_constraint_mass_timeline obj) {
	PhysicsConstraintMassTimeline *derived = (PhysicsConstraintMassTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_mass_timeline_cast_to_constraint_timeline(spine_physics_constraint_mass_timeline obj) {
	PhysicsConstraintMassTimeline *derived = (PhysicsConstraintMassTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_physics_constraint_timeline spine_physics_constraint_mix_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_mix_timeline obj) {
	PhysicsConstraintMixTimeline *derived = (PhysicsConstraintMixTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_mix_timeline_cast_to_constraint_timeline1(spine_physics_constraint_mix_timeline obj) {
	PhysicsConstraintMixTimeline *derived = (PhysicsConstraintMixTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_mix_timeline_cast_to_curve_timeline1(spine_physics_constraint_mix_timeline obj) {
	PhysicsConstraintMixTimeline *derived = (PhysicsConstraintMixTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_mix_timeline_cast_to_curve_timeline(spine_physics_constraint_mix_timeline obj) {
	PhysicsConstraintMixTimeline *derived = (PhysicsConstraintMixTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_mix_timeline_cast_to_timeline(spine_physics_constraint_mix_timeline obj) {
	PhysicsConstraintMixTimeline *derived = (PhysicsConstraintMixTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_mix_timeline_cast_to_constraint_timeline(spine_physics_constraint_mix_timeline obj) {
	PhysicsConstraintMixTimeline *derived = (PhysicsConstraintMixTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_timeline spine_physics_constraint_reset_timeline_cast_to_timeline(spine_physics_constraint_reset_timeline obj) {
	PhysicsConstraintResetTimeline *derived = (PhysicsConstraintResetTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_reset_timeline_cast_to_constraint_timeline(spine_physics_constraint_reset_timeline obj) {
	PhysicsConstraintResetTimeline *derived = (PhysicsConstraintResetTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_physics_constraint_timeline spine_physics_constraint_strength_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_strength_timeline obj) {
	PhysicsConstraintStrengthTimeline *derived = (PhysicsConstraintStrengthTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_strength_timeline_cast_to_constraint_timeline1(spine_physics_constraint_strength_timeline obj) {
	PhysicsConstraintStrengthTimeline *derived = (PhysicsConstraintStrengthTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_strength_timeline_cast_to_curve_timeline1(spine_physics_constraint_strength_timeline obj) {
	PhysicsConstraintStrengthTimeline *derived = (PhysicsConstraintStrengthTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_strength_timeline_cast_to_curve_timeline(spine_physics_constraint_strength_timeline obj) {
	PhysicsConstraintStrengthTimeline *derived = (PhysicsConstraintStrengthTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_strength_timeline_cast_to_timeline(spine_physics_constraint_strength_timeline obj) {
	PhysicsConstraintStrengthTimeline *derived = (PhysicsConstraintStrengthTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_strength_timeline_cast_to_constraint_timeline(spine_physics_constraint_strength_timeline obj) {
	PhysicsConstraintStrengthTimeline *derived = (PhysicsConstraintStrengthTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_timeline_cast_to_constraint_timeline1(spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *derived = (PhysicsConstraintTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_timeline_cast_to_curve_timeline1(spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *derived = (PhysicsConstraintTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_timeline_cast_to_curve_timeline(spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *derived = (PhysicsConstraintTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_timeline_cast_to_timeline(spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *derived = (PhysicsConstraintTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_timeline_cast_to_constraint_timeline(spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *derived = (PhysicsConstraintTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_physics_constraint_timeline spine_physics_constraint_wind_timeline_cast_to_physics_constraint_timeline(
	spine_physics_constraint_wind_timeline obj) {
	PhysicsConstraintWindTimeline *derived = (PhysicsConstraintWindTimeline *) obj;
	PhysicsConstraintTimeline *base = static_cast<PhysicsConstraintTimeline *>(derived);
	return (spine_physics_constraint_timeline) base;
}

spine_constraint_timeline1 spine_physics_constraint_wind_timeline_cast_to_constraint_timeline1(spine_physics_constraint_wind_timeline obj) {
	PhysicsConstraintWindTimeline *derived = (PhysicsConstraintWindTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_physics_constraint_wind_timeline_cast_to_curve_timeline1(spine_physics_constraint_wind_timeline obj) {
	PhysicsConstraintWindTimeline *derived = (PhysicsConstraintWindTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_physics_constraint_wind_timeline_cast_to_curve_timeline(spine_physics_constraint_wind_timeline obj) {
	PhysicsConstraintWindTimeline *derived = (PhysicsConstraintWindTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_physics_constraint_wind_timeline_cast_to_timeline(spine_physics_constraint_wind_timeline obj) {
	PhysicsConstraintWindTimeline *derived = (PhysicsConstraintWindTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_physics_constraint_wind_timeline_cast_to_constraint_timeline(spine_physics_constraint_wind_timeline obj) {
	PhysicsConstraintWindTimeline *derived = (PhysicsConstraintWindTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_attachment spine_point_attachment_cast_to_attachment(spine_point_attachment obj) {
	PointAttachment *derived = (PointAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_range_constraint_base spine_range_constraint_cast_to_range_constraint_base(spine_range_constraint obj) {
	RangeConstraint *derived = (RangeConstraint *) obj;
	RangeConstraintBase *base = static_cast<RangeConstraintBase *>(derived);
	return (spine_range_constraint_base) base;
}

spine_posed spine_range_constraint_cast_to_posed(spine_range_constraint obj) {
	RangeConstraint *derived = (RangeConstraint *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_range_constraint_cast_to_posed_active(spine_range_constraint obj) {
	RangeConstraint *derived = (RangeConstraint *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_range_constraint_cast_to_constraint(spine_range_constraint obj) {
	RangeConstraint *derived = (RangeConstraint *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed spine_range_constraint_base_cast_to_posed(spine_range_constraint_base obj) {
	RangeConstraintBase *derived = (RangeConstraintBase *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_range_constraint_base_cast_to_posed_active(spine_range_constraint_base obj) {
	RangeConstraintBase *derived = (RangeConstraintBase *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_range_constraint_base_cast_to_constraint(spine_range_constraint_base obj) {
	RangeConstraintBase *derived = (RangeConstraintBase *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed_data spine_range_constraint_data_cast_to_posed_data(spine_range_constraint_data obj) {
	RangeConstraintData *derived = (RangeConstraintData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_constraint_data spine_range_constraint_data_cast_to_constraint_data(spine_range_constraint_data obj) {
	RangeConstraintData *derived = (RangeConstraintData *) obj;
	ConstraintData *base = static_cast<ConstraintData *>(derived);
	return (spine_constraint_data) base;
}

spine_constraint_timeline1 spine_range_constraint_mix_timeline_cast_to_constraint_timeline1(spine_range_constraint_mix_timeline obj) {
	RangeConstraintMixTimeline *derived = (RangeConstraintMixTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_range_constraint_mix_timeline_cast_to_curve_timeline1(spine_range_constraint_mix_timeline obj) {
	RangeConstraintMixTimeline *derived = (RangeConstraintMixTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_range_constraint_mix_timeline_cast_to_curve_timeline(spine_range_constraint_mix_timeline obj) {
	RangeConstraintMixTimeline *derived = (RangeConstraintMixTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_range_constraint_mix_timeline_cast_to_timeline(spine_range_constraint_mix_timeline obj) {
	RangeConstraintMixTimeline *derived = (RangeConstraintMixTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_range_constraint_mix_timeline_cast_to_constraint_timeline(spine_range_constraint_mix_timeline obj) {
	RangeConstraintMixTimeline *derived = (RangeConstraintMixTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_curve_timeline spine_range_constraint_timeline_cast_to_curve_timeline(spine_range_constraint_timeline obj) {
	RangeConstraintTimeline *derived = (RangeConstraintTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_range_constraint_timeline_cast_to_timeline(spine_range_constraint_timeline obj) {
	RangeConstraintTimeline *derived = (RangeConstraintTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_range_constraint_timeline_cast_to_constraint_timeline(spine_range_constraint_timeline obj) {
	RangeConstraintTimeline *derived = (RangeConstraintTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_attachment spine_region_attachment_cast_to_attachment(spine_region_attachment obj) {
	RegionAttachment *derived = (RegionAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_curve_timeline spine_rgb2_timeline_cast_to_curve_timeline(spine_rgb2_timeline obj) {
	RGB2Timeline *derived = (RGB2Timeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_rgb2_timeline_cast_to_timeline(spine_rgb2_timeline obj) {
	RGB2Timeline *derived = (RGB2Timeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_curve_timeline spine_rgba2_timeline_cast_to_curve_timeline(spine_rgba2_timeline obj) {
	RGBA2Timeline *derived = (RGBA2Timeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_rgba2_timeline_cast_to_timeline(spine_rgba2_timeline obj) {
	RGBA2Timeline *derived = (RGBA2Timeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_curve_timeline spine_rgba_timeline_cast_to_curve_timeline(spine_rgba_timeline obj) {
	RGBATimeline *derived = (RGBATimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_rgba_timeline_cast_to_timeline(spine_rgba_timeline obj) {
	RGBATimeline *derived = (RGBATimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_curve_timeline spine_rgb_timeline_cast_to_curve_timeline(spine_rgb_timeline obj) {
	RGBTimeline *derived = (RGBTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_rgb_timeline_cast_to_timeline(spine_rgb_timeline obj) {
	RGBTimeline *derived = (RGBTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline1 spine_rotate_timeline_cast_to_bone_timeline1(spine_rotate_timeline obj) {
	RotateTimeline *derived = (RotateTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_rotate_timeline_cast_to_curve_timeline1(spine_rotate_timeline obj) {
	RotateTimeline *derived = (RotateTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_rotate_timeline_cast_to_curve_timeline(spine_rotate_timeline obj) {
	RotateTimeline *derived = (RotateTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_rotate_timeline_cast_to_timeline(spine_rotate_timeline obj) {
	RotateTimeline *derived = (RotateTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_rotate_timeline_cast_to_bone_timeline(spine_rotate_timeline obj) {
	RotateTimeline *derived = (RotateTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline2 spine_scale_timeline_cast_to_bone_timeline2(spine_scale_timeline obj) {
	ScaleTimeline *derived = (ScaleTimeline *) obj;
	BoneTimeline2 *base = static_cast<BoneTimeline2 *>(derived);
	return (spine_bone_timeline2) base;
}

spine_curve_timeline spine_scale_timeline_cast_to_curve_timeline(spine_scale_timeline obj) {
	ScaleTimeline *derived = (ScaleTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_scale_timeline_cast_to_timeline(spine_scale_timeline obj) {
	ScaleTimeline *derived = (ScaleTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_scale_timeline_cast_to_bone_timeline(spine_scale_timeline obj) {
	ScaleTimeline *derived = (ScaleTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline1 spine_scale_x_timeline_cast_to_bone_timeline1(spine_scale_x_timeline obj) {
	ScaleXTimeline *derived = (ScaleXTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_scale_x_timeline_cast_to_curve_timeline1(spine_scale_x_timeline obj) {
	ScaleXTimeline *derived = (ScaleXTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_scale_x_timeline_cast_to_curve_timeline(spine_scale_x_timeline obj) {
	ScaleXTimeline *derived = (ScaleXTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_scale_x_timeline_cast_to_timeline(spine_scale_x_timeline obj) {
	ScaleXTimeline *derived = (ScaleXTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_scale_x_timeline_cast_to_bone_timeline(spine_scale_x_timeline obj) {
	ScaleXTimeline *derived = (ScaleXTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline1 spine_scale_y_timeline_cast_to_bone_timeline1(spine_scale_y_timeline obj) {
	ScaleYTimeline *derived = (ScaleYTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_scale_y_timeline_cast_to_curve_timeline1(spine_scale_y_timeline obj) {
	ScaleYTimeline *derived = (ScaleYTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_scale_y_timeline_cast_to_curve_timeline(spine_scale_y_timeline obj) {
	ScaleYTimeline *derived = (ScaleYTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_scale_y_timeline_cast_to_timeline(spine_scale_y_timeline obj) {
	ScaleYTimeline *derived = (ScaleYTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_scale_y_timeline_cast_to_bone_timeline(spine_scale_y_timeline obj) {
	ScaleYTimeline *derived = (ScaleYTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_attachment spine_scissor_attachment_cast_to_attachment(spine_scissor_attachment obj) {
	ScissorAttachment *derived = (ScissorAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_curve_timeline spine_scissor_timeline_cast_to_curve_timeline(spine_scissor_timeline obj) {
	ScissorTimeline *derived = (ScissorTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_scissor_timeline_cast_to_timeline(spine_scissor_timeline obj) {
	ScissorTimeline *derived = (ScissorTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_scissor_timeline_cast_to_slot_timeline(spine_scissor_timeline obj) {
	ScissorTimeline *derived = (ScissorTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_timeline spine_sequence_timeline_cast_to_timeline(spine_sequence_timeline obj) {
	SequenceTimeline *derived = (SequenceTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_sequence_timeline_cast_to_slot_timeline(spine_sequence_timeline obj) {
	SequenceTimeline *derived = (SequenceTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_vertex_attachment spine_shape_attachment_cast_to_vertex_attachment(spine_shape_attachment obj) {
	ShapeAttachment *derived = (ShapeAttachment *) obj;
	VertexAttachment *base = static_cast<VertexAttachment *>(derived);
	return (spine_vertex_attachment) base;
}

spine_attachment spine_shape_attachment_cast_to_attachment(spine_shape_attachment obj) {
	ShapeAttachment *derived = (ShapeAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

spine_bone_timeline2 spine_shear_timeline_cast_to_bone_timeline2(spine_shear_timeline obj) {
	ShearTimeline *derived = (ShearTimeline *) obj;
	BoneTimeline2 *base = static_cast<BoneTimeline2 *>(derived);
	return (spine_bone_timeline2) base;
}

spine_curve_timeline spine_shear_timeline_cast_to_curve_timeline(spine_shear_timeline obj) {
	ShearTimeline *derived = (ShearTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_shear_timeline_cast_to_timeline(spine_shear_timeline obj) {
	ShearTimeline *derived = (ShearTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_shear_timeline_cast_to_bone_timeline(spine_shear_timeline obj) {
	ShearTimeline *derived = (ShearTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline1 spine_shear_x_timeline_cast_to_bone_timeline1(spine_shear_x_timeline obj) {
	ShearXTimeline *derived = (ShearXTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_shear_x_timeline_cast_to_curve_timeline1(spine_shear_x_timeline obj) {
	ShearXTimeline *derived = (ShearXTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_shear_x_timeline_cast_to_curve_timeline(spine_shear_x_timeline obj) {
	ShearXTimeline *derived = (ShearXTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_shear_x_timeline_cast_to_timeline(spine_shear_x_timeline obj) {
	ShearXTimeline *derived = (ShearXTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_shear_x_timeline_cast_to_bone_timeline(spine_shear_x_timeline obj) {
	ShearXTimeline *derived = (ShearXTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline1 spine_shear_y_timeline_cast_to_bone_timeline1(spine_shear_y_timeline obj) {
	ShearYTimeline *derived = (ShearYTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_shear_y_timeline_cast_to_curve_timeline1(spine_shear_y_timeline obj) {
	ShearYTimeline *derived = (ShearYTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_shear_y_timeline_cast_to_curve_timeline(spine_shear_y_timeline obj) {
	ShearYTimeline *derived = (ShearYTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_shear_y_timeline_cast_to_timeline(spine_shear_y_timeline obj) {
	ShearYTimeline *derived = (ShearYTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_shear_y_timeline_cast_to_bone_timeline(spine_shear_y_timeline obj) {
	ShearYTimeline *derived = (ShearYTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_skeleton_loader spine_skeleton_binary_cast_to_skeleton_loader(spine_skeleton_binary obj) {
	SkeletonBinary *derived = (SkeletonBinary *) obj;
	SkeletonLoader *base = static_cast<SkeletonLoader *>(derived);
	return (spine_skeleton_loader) base;
}

spine_skeleton_loader spine_skeleton_json_cast_to_skeleton_loader(spine_skeleton_json obj) {
	SkeletonJson *derived = (SkeletonJson *) obj;
	SkeletonLoader *base = static_cast<SkeletonLoader *>(derived);
	return (spine_skeleton_loader) base;
}

spine_slider_base spine_slider_cast_to_slider_base(spine_slider obj) {
	Slider *derived = (Slider *) obj;
	SliderBase *base = static_cast<SliderBase *>(derived);
	return (spine_slider_base) base;
}

spine_posed spine_slider_cast_to_posed(spine_slider obj) {
	Slider *derived = (Slider *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_slider_cast_to_posed_active(spine_slider obj) {
	Slider *derived = (Slider *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_slider_cast_to_constraint(spine_slider obj) {
	Slider *derived = (Slider *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed spine_slider_base_cast_to_posed(spine_slider_base obj) {
	SliderBase *derived = (SliderBase *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_slider_base_cast_to_posed_active(spine_slider_base obj) {
	SliderBase *derived = (SliderBase *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_slider_base_cast_to_constraint(spine_slider_base obj) {
	SliderBase *derived = (SliderBase *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed_data spine_slider_data_cast_to_posed_data(spine_slider_data obj) {
	SliderData *derived = (SliderData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_constraint_data spine_slider_data_cast_to_constraint_data(spine_slider_data obj) {
	SliderData *derived = (SliderData *) obj;
	ConstraintData *base = static_cast<ConstraintData *>(derived);
	return (spine_constraint_data) base;
}

spine_constraint_timeline1 spine_slider_mix_timeline_cast_to_constraint_timeline1(spine_slider_mix_timeline obj) {
	SliderMixTimeline *derived = (SliderMixTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_slider_mix_timeline_cast_to_curve_timeline1(spine_slider_mix_timeline obj) {
	SliderMixTimeline *derived = (SliderMixTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_slider_mix_timeline_cast_to_curve_timeline(spine_slider_mix_timeline obj) {
	SliderMixTimeline *derived = (SliderMixTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slider_mix_timeline_cast_to_timeline(spine_slider_mix_timeline obj) {
	SliderMixTimeline *derived = (SliderMixTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_slider_mix_timeline_cast_to_constraint_timeline(spine_slider_mix_timeline obj) {
	SliderMixTimeline *derived = (SliderMixTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_constraint_timeline1 spine_slider_timeline_cast_to_constraint_timeline1(spine_slider_timeline obj) {
	SliderTimeline *derived = (SliderTimeline *) obj;
	ConstraintTimeline1 *base = static_cast<ConstraintTimeline1 *>(derived);
	return (spine_constraint_timeline1) base;
}

spine_curve_timeline1 spine_slider_timeline_cast_to_curve_timeline1(spine_slider_timeline obj) {
	SliderTimeline *derived = (SliderTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_slider_timeline_cast_to_curve_timeline(spine_slider_timeline obj) {
	SliderTimeline *derived = (SliderTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slider_timeline_cast_to_timeline(spine_slider_timeline obj) {
	SliderTimeline *derived = (SliderTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_slider_timeline_cast_to_constraint_timeline(spine_slider_timeline obj) {
	SliderTimeline *derived = (SliderTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_posed spine_slot_cast_to_posed(spine_slot obj) {
	Slot *derived = (Slot *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_alpha_timeline spine_slot_alpha_timeline_cast_to_alpha_timeline(spine_slot_alpha_timeline obj) {
	SlotAlphaTimeline *derived = (SlotAlphaTimeline *) obj;
	AlphaTimeline *base = static_cast<AlphaTimeline *>(derived);
	return (spine_alpha_timeline) base;
}

spine_curve_timeline1 spine_slot_alpha_timeline_cast_to_curve_timeline1(spine_slot_alpha_timeline obj) {
	SlotAlphaTimeline *derived = (SlotAlphaTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_slot_alpha_timeline_cast_to_curve_timeline(spine_slot_alpha_timeline obj) {
	SlotAlphaTimeline *derived = (SlotAlphaTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slot_alpha_timeline_cast_to_timeline(spine_slot_alpha_timeline obj) {
	SlotAlphaTimeline *derived = (SlotAlphaTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_slot_alpha_timeline_cast_to_slot_timeline(spine_slot_alpha_timeline obj) {
	SlotAlphaTimeline *derived = (SlotAlphaTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_blend_timeline spine_slot_blend_timeline_cast_to_blend_timeline(spine_slot_blend_timeline obj) {
	SlotBlendTimeline *derived = (SlotBlendTimeline *) obj;
	BlendTimeline *base = static_cast<BlendTimeline *>(derived);
	return (spine_blend_timeline) base;
}

spine_curve_timeline spine_slot_blend_timeline_cast_to_curve_timeline(spine_slot_blend_timeline obj) {
	SlotBlendTimeline *derived = (SlotBlendTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slot_blend_timeline_cast_to_timeline(spine_slot_blend_timeline obj) {
	SlotBlendTimeline *derived = (SlotBlendTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_slot_blend_timeline_cast_to_slot_timeline(spine_slot_blend_timeline obj) {
	SlotBlendTimeline *derived = (SlotBlendTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_posed_data spine_slot_data_cast_to_posed_data(spine_slot_data obj) {
	SlotData *derived = (SlotData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_blend_pose spine_slot_pose_cast_to_blend_pose(spine_slot_pose obj) {
	SlotPose *derived = (SlotPose *) obj;
	BlendPose *base = static_cast<BlendPose *>(derived);
	return (spine_blend_pose) base;
}

spine_rgb2_timeline spine_slot_rgb2_timeline_cast_to_rgb2_timeline(spine_slot_rgb2_timeline obj) {
	SlotRGB2Timeline *derived = (SlotRGB2Timeline *) obj;
	RGB2Timeline *base = static_cast<RGB2Timeline *>(derived);
	return (spine_rgb2_timeline) base;
}

spine_curve_timeline spine_slot_rgb2_timeline_cast_to_curve_timeline(spine_slot_rgb2_timeline obj) {
	SlotRGB2Timeline *derived = (SlotRGB2Timeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slot_rgb2_timeline_cast_to_timeline(spine_slot_rgb2_timeline obj) {
	SlotRGB2Timeline *derived = (SlotRGB2Timeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_slot_rgb2_timeline_cast_to_slot_timeline(spine_slot_rgb2_timeline obj) {
	SlotRGB2Timeline *derived = (SlotRGB2Timeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_rgba2_timeline spine_slot_rgba2_timeline_cast_to_rgba2_timeline(spine_slot_rgba2_timeline obj) {
	SlotRGBA2Timeline *derived = (SlotRGBA2Timeline *) obj;
	RGBA2Timeline *base = static_cast<RGBA2Timeline *>(derived);
	return (spine_rgba2_timeline) base;
}

spine_curve_timeline spine_slot_rgba2_timeline_cast_to_curve_timeline(spine_slot_rgba2_timeline obj) {
	SlotRGBA2Timeline *derived = (SlotRGBA2Timeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slot_rgba2_timeline_cast_to_timeline(spine_slot_rgba2_timeline obj) {
	SlotRGBA2Timeline *derived = (SlotRGBA2Timeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_slot_rgba2_timeline_cast_to_slot_timeline(spine_slot_rgba2_timeline obj) {
	SlotRGBA2Timeline *derived = (SlotRGBA2Timeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_rgba_timeline spine_slot_rgba_timeline_cast_to_rgba_timeline(spine_slot_rgba_timeline obj) {
	SlotRGBATimeline *derived = (SlotRGBATimeline *) obj;
	RGBATimeline *base = static_cast<RGBATimeline *>(derived);
	return (spine_rgba_timeline) base;
}

spine_curve_timeline spine_slot_rgba_timeline_cast_to_curve_timeline(spine_slot_rgba_timeline obj) {
	SlotRGBATimeline *derived = (SlotRGBATimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slot_rgba_timeline_cast_to_timeline(spine_slot_rgba_timeline obj) {
	SlotRGBATimeline *derived = (SlotRGBATimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_slot_rgba_timeline_cast_to_slot_timeline(spine_slot_rgba_timeline obj) {
	SlotRGBATimeline *derived = (SlotRGBATimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_rgb_timeline spine_slot_rgb_timeline_cast_to_rgb_timeline(spine_slot_rgb_timeline obj) {
	SlotRGBTimeline *derived = (SlotRGBTimeline *) obj;
	RGBTimeline *base = static_cast<RGBTimeline *>(derived);
	return (spine_rgb_timeline) base;
}

spine_curve_timeline spine_slot_rgb_timeline_cast_to_curve_timeline(spine_slot_rgb_timeline obj) {
	SlotRGBTimeline *derived = (SlotRGBTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_slot_rgb_timeline_cast_to_timeline(spine_slot_rgb_timeline obj) {
	SlotRGBTimeline *derived = (SlotRGBTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_slot_timeline spine_slot_rgb_timeline_cast_to_slot_timeline(spine_slot_rgb_timeline obj) {
	SlotRGBTimeline *derived = (SlotRGBTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_style spine_stroke_cast_to_style(spine_stroke obj) {
	Stroke *derived = (Stroke *) obj;
	Style *base = static_cast<Style *>(derived);
	return (spine_style) base;
}

spine_percent_timeline spine_style_array_timeline_cast_to_percent_timeline(spine_style_array_timeline obj) {
	StyleArrayTimeline *derived = (StyleArrayTimeline *) obj;
	PercentTimeline *base = static_cast<PercentTimeline *>(derived);
	return (spine_percent_timeline) base;
}

spine_curve_timeline spine_style_array_timeline_cast_to_curve_timeline(spine_style_array_timeline obj) {
	StyleArrayTimeline *derived = (StyleArrayTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_style_array_timeline_cast_to_timeline(spine_style_array_timeline obj) {
	StyleArrayTimeline *derived = (StyleArrayTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_style_timeline spine_style_array_timeline_cast_to_style_timeline(spine_style_array_timeline obj) {
	StyleArrayTimeline *derived = (StyleArrayTimeline *) obj;
	StyleTimeline *base = static_cast<StyleTimeline *>(derived);
	return (spine_style_timeline) base;
}

spine_slot_timeline spine_style_array_timeline_cast_to_slot_timeline(spine_style_array_timeline obj) {
	StyleArrayTimeline *derived = (StyleArrayTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_timeline spine_style_bool_timeline_cast_to_timeline(spine_style_bool_timeline obj) {
	StyleBoolTimeline *derived = (StyleBoolTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_style_timeline spine_style_bool_timeline_cast_to_style_timeline(spine_style_bool_timeline obj) {
	StyleBoolTimeline *derived = (StyleBoolTimeline *) obj;
	StyleTimeline *base = static_cast<StyleTimeline *>(derived);
	return (spine_style_timeline) base;
}

spine_slot_timeline spine_style_bool_timeline_cast_to_slot_timeline(spine_style_bool_timeline obj) {
	StyleBoolTimeline *derived = (StyleBoolTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_curve_timeline spine_style_color_timeline_cast_to_curve_timeline(spine_style_color_timeline obj) {
	StyleColorTimeline *derived = (StyleColorTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_style_color_timeline_cast_to_timeline(spine_style_color_timeline obj) {
	StyleColorTimeline *derived = (StyleColorTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_style_timeline spine_style_color_timeline_cast_to_style_timeline(spine_style_color_timeline obj) {
	StyleColorTimeline *derived = (StyleColorTimeline *) obj;
	StyleTimeline *base = static_cast<StyleTimeline *>(derived);
	return (spine_style_timeline) base;
}

spine_slot_timeline spine_style_color_timeline_cast_to_slot_timeline(spine_style_color_timeline obj) {
	StyleColorTimeline *derived = (StyleColorTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_timeline spine_style_sequence_timeline_cast_to_timeline(spine_style_sequence_timeline obj) {
	StyleSequenceTimeline *derived = (StyleSequenceTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_style_timeline spine_style_sequence_timeline_cast_to_style_timeline(spine_style_sequence_timeline obj) {
	StyleSequenceTimeline *derived = (StyleSequenceTimeline *) obj;
	StyleTimeline *base = static_cast<StyleTimeline *>(derived);
	return (spine_style_timeline) base;
}

spine_slot_timeline spine_style_sequence_timeline_cast_to_slot_timeline(spine_style_sequence_timeline obj) {
	StyleSequenceTimeline *derived = (StyleSequenceTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_slot_timeline spine_style_timeline_cast_to_slot_timeline(spine_style_timeline obj) {
	StyleTimeline *derived = (StyleTimeline *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_curve_timeline1 spine_style_timeline1_cast_to_curve_timeline1(spine_style_timeline1 obj) {
	StyleTimeline1 *derived = (StyleTimeline1 *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_style_timeline1_cast_to_curve_timeline(spine_style_timeline1 obj) {
	StyleTimeline1 *derived = (StyleTimeline1 *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_style_timeline1_cast_to_timeline(spine_style_timeline1 obj) {
	StyleTimeline1 *derived = (StyleTimeline1 *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_style_timeline spine_style_timeline1_cast_to_style_timeline(spine_style_timeline1 obj) {
	StyleTimeline1 *derived = (StyleTimeline1 *) obj;
	StyleTimeline *base = static_cast<StyleTimeline *>(derived);
	return (spine_style_timeline) base;
}

spine_slot_timeline spine_style_timeline1_cast_to_slot_timeline(spine_style_timeline1 obj) {
	StyleTimeline1 *derived = (StyleTimeline1 *) obj;
	SlotTimeline *base = static_cast<SlotTimeline *>(derived);
	return (spine_slot_timeline) base;
}

spine_to_property spine_to_direction_cast_to_to_property(spine_to_direction obj) {
	ToDirection *derived = (ToDirection *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_distance_cast_to_to_property(spine_to_distance obj) {
	ToDistance *derived = (ToDistance *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_rotate_cast_to_to_property(spine_to_rotate obj) {
	ToRotate *derived = (ToRotate *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_scale_x_cast_to_to_property(spine_to_scale_x obj) {
	ToScaleX *derived = (ToScaleX *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_scale_y_cast_to_to_property(spine_to_scale_y obj) {
	ToScaleY *derived = (ToScaleY *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_shear_y_cast_to_to_property(spine_to_shear_y obj) {
	ToShearY *derived = (ToShearY *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_x_cast_to_to_property(spine_to_x obj) {
	ToX *derived = (ToX *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_to_property spine_to_y_cast_to_to_property(spine_to_y obj) {
	ToY *derived = (ToY *) obj;
	ToProperty *base = static_cast<ToProperty *>(derived);
	return (spine_to_property) base;
}

spine_transform_constraint_base spine_transform_constraint_cast_to_transform_constraint_base(spine_transform_constraint obj) {
	TransformConstraint *derived = (TransformConstraint *) obj;
	TransformConstraintBase *base = static_cast<TransformConstraintBase *>(derived);
	return (spine_transform_constraint_base) base;
}

spine_posed spine_transform_constraint_cast_to_posed(spine_transform_constraint obj) {
	TransformConstraint *derived = (TransformConstraint *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_transform_constraint_cast_to_posed_active(spine_transform_constraint obj) {
	TransformConstraint *derived = (TransformConstraint *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_transform_constraint_cast_to_constraint(spine_transform_constraint obj) {
	TransformConstraint *derived = (TransformConstraint *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed spine_transform_constraint_base_cast_to_posed(spine_transform_constraint_base obj) {
	TransformConstraintBase *derived = (TransformConstraintBase *) obj;
	Posed *base = static_cast<Posed *>(derived);
	return (spine_posed) base;
}

spine_posed_active spine_transform_constraint_base_cast_to_posed_active(spine_transform_constraint_base obj) {
	TransformConstraintBase *derived = (TransformConstraintBase *) obj;
	PosedActive *base = static_cast<PosedActive *>(derived);
	return (spine_posed_active) base;
}

spine_constraint spine_transform_constraint_base_cast_to_constraint(spine_transform_constraint_base obj) {
	TransformConstraintBase *derived = (TransformConstraintBase *) obj;
	Constraint *base = static_cast<Constraint *>(derived);
	return (spine_constraint) base;
}

spine_posed_data spine_transform_constraint_data_cast_to_posed_data(spine_transform_constraint_data obj) {
	TransformConstraintData *derived = (TransformConstraintData *) obj;
	PosedData *base = static_cast<PosedData *>(derived);
	return (spine_posed_data) base;
}

spine_constraint_data spine_transform_constraint_data_cast_to_constraint_data(spine_transform_constraint_data obj) {
	TransformConstraintData *derived = (TransformConstraintData *) obj;
	ConstraintData *base = static_cast<ConstraintData *>(derived);
	return (spine_constraint_data) base;
}

spine_curve_timeline spine_transform_constraint_timeline_cast_to_curve_timeline(spine_transform_constraint_timeline obj) {
	TransformConstraintTimeline *derived = (TransformConstraintTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_transform_constraint_timeline_cast_to_timeline(spine_transform_constraint_timeline obj) {
	TransformConstraintTimeline *derived = (TransformConstraintTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_constraint_timeline spine_transform_constraint_timeline_cast_to_constraint_timeline(spine_transform_constraint_timeline obj) {
	TransformConstraintTimeline *derived = (TransformConstraintTimeline *) obj;
	ConstraintTimeline *base = static_cast<ConstraintTimeline *>(derived);
	return (spine_constraint_timeline) base;
}

spine_bone_timeline2 spine_translate_timeline_cast_to_bone_timeline2(spine_translate_timeline obj) {
	TranslateTimeline *derived = (TranslateTimeline *) obj;
	BoneTimeline2 *base = static_cast<BoneTimeline2 *>(derived);
	return (spine_bone_timeline2) base;
}

spine_curve_timeline spine_translate_timeline_cast_to_curve_timeline(spine_translate_timeline obj) {
	TranslateTimeline *derived = (TranslateTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_translate_timeline_cast_to_timeline(spine_translate_timeline obj) {
	TranslateTimeline *derived = (TranslateTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_translate_timeline_cast_to_bone_timeline(spine_translate_timeline obj) {
	TranslateTimeline *derived = (TranslateTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline1 spine_translate_x_timeline_cast_to_bone_timeline1(spine_translate_x_timeline obj) {
	TranslateXTimeline *derived = (TranslateXTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_translate_x_timeline_cast_to_curve_timeline1(spine_translate_x_timeline obj) {
	TranslateXTimeline *derived = (TranslateXTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_translate_x_timeline_cast_to_curve_timeline(spine_translate_x_timeline obj) {
	TranslateXTimeline *derived = (TranslateXTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_translate_x_timeline_cast_to_timeline(spine_translate_x_timeline obj) {
	TranslateXTimeline *derived = (TranslateXTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_translate_x_timeline_cast_to_bone_timeline(spine_translate_x_timeline obj) {
	TranslateXTimeline *derived = (TranslateXTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_bone_timeline1 spine_translate_y_timeline_cast_to_bone_timeline1(spine_translate_y_timeline obj) {
	TranslateYTimeline *derived = (TranslateYTimeline *) obj;
	BoneTimeline1 *base = static_cast<BoneTimeline1 *>(derived);
	return (spine_bone_timeline1) base;
}

spine_curve_timeline1 spine_translate_y_timeline_cast_to_curve_timeline1(spine_translate_y_timeline obj) {
	TranslateYTimeline *derived = (TranslateYTimeline *) obj;
	CurveTimeline1 *base = static_cast<CurveTimeline1 *>(derived);
	return (spine_curve_timeline1) base;
}

spine_curve_timeline spine_translate_y_timeline_cast_to_curve_timeline(spine_translate_y_timeline obj) {
	TranslateYTimeline *derived = (TranslateYTimeline *) obj;
	CurveTimeline *base = static_cast<CurveTimeline *>(derived);
	return (spine_curve_timeline) base;
}

spine_timeline spine_translate_y_timeline_cast_to_timeline(spine_translate_y_timeline obj) {
	TranslateYTimeline *derived = (TranslateYTimeline *) obj;
	Timeline *base = static_cast<Timeline *>(derived);
	return (spine_timeline) base;
}

spine_bone_timeline spine_translate_y_timeline_cast_to_bone_timeline(spine_translate_y_timeline obj) {
	TranslateYTimeline *derived = (TranslateYTimeline *) obj;
	BoneTimeline *base = static_cast<BoneTimeline *>(derived);
	return (spine_bone_timeline) base;
}

spine_attachment spine_vertex_attachment_cast_to_attachment(spine_vertex_attachment obj) {
	VertexAttachment *derived = (VertexAttachment *) obj;
	Attachment *base = static_cast<Attachment *>(derived);
	return (spine_attachment) base;
}

// Downcast function implementations
spine_alpha_timeline spine_curve_timeline1_cast_to_alpha_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	AlphaTimeline *derived = static_cast<AlphaTimeline *>(base);
	return (spine_alpha_timeline) derived;
}

spine_bone_timeline1 spine_curve_timeline1_cast_to_bone_timeline1(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	BoneTimeline1 *derived = static_cast<BoneTimeline1 *>(base);
	return (spine_bone_timeline1) derived;
}

spine_constraint_timeline1 spine_curve_timeline1_cast_to_constraint_timeline1(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	ConstraintTimeline1 *derived = static_cast<ConstraintTimeline1 *>(base);
	return (spine_constraint_timeline1) derived;
}

spine_group_alpha_timeline spine_curve_timeline1_cast_to_group_alpha_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	GroupAlphaTimeline *derived = static_cast<GroupAlphaTimeline *>(base);
	return (spine_group_alpha_timeline) derived;
}

spine_path_constraint_position_timeline spine_curve_timeline1_cast_to_path_constraint_position_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PathConstraintPositionTimeline *derived = static_cast<PathConstraintPositionTimeline *>(base);
	return (spine_path_constraint_position_timeline) derived;
}

spine_path_constraint_spacing_timeline spine_curve_timeline1_cast_to_path_constraint_spacing_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PathConstraintSpacingTimeline *derived = static_cast<PathConstraintSpacingTimeline *>(base);
	return (spine_path_constraint_spacing_timeline) derived;
}

spine_physics_constraint_damping_timeline spine_curve_timeline1_cast_to_physics_constraint_damping_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintDampingTimeline *derived = static_cast<PhysicsConstraintDampingTimeline *>(base);
	return (spine_physics_constraint_damping_timeline) derived;
}

spine_physics_constraint_gravity_timeline spine_curve_timeline1_cast_to_physics_constraint_gravity_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintGravityTimeline *derived = static_cast<PhysicsConstraintGravityTimeline *>(base);
	return (spine_physics_constraint_gravity_timeline) derived;
}

spine_physics_constraint_inertia_timeline spine_curve_timeline1_cast_to_physics_constraint_inertia_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintInertiaTimeline *derived = static_cast<PhysicsConstraintInertiaTimeline *>(base);
	return (spine_physics_constraint_inertia_timeline) derived;
}

spine_physics_constraint_mass_timeline spine_curve_timeline1_cast_to_physics_constraint_mass_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintMassTimeline *derived = static_cast<PhysicsConstraintMassTimeline *>(base);
	return (spine_physics_constraint_mass_timeline) derived;
}

spine_physics_constraint_mix_timeline spine_curve_timeline1_cast_to_physics_constraint_mix_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintMixTimeline *derived = static_cast<PhysicsConstraintMixTimeline *>(base);
	return (spine_physics_constraint_mix_timeline) derived;
}

spine_physics_constraint_strength_timeline spine_curve_timeline1_cast_to_physics_constraint_strength_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintStrengthTimeline *derived = static_cast<PhysicsConstraintStrengthTimeline *>(base);
	return (spine_physics_constraint_strength_timeline) derived;
}

spine_physics_constraint_timeline spine_curve_timeline1_cast_to_physics_constraint_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintTimeline *derived = static_cast<PhysicsConstraintTimeline *>(base);
	return (spine_physics_constraint_timeline) derived;
}

spine_physics_constraint_wind_timeline spine_curve_timeline1_cast_to_physics_constraint_wind_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	PhysicsConstraintWindTimeline *derived = static_cast<PhysicsConstraintWindTimeline *>(base);
	return (spine_physics_constraint_wind_timeline) derived;
}

spine_range_constraint_mix_timeline spine_curve_timeline1_cast_to_range_constraint_mix_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	RangeConstraintMixTimeline *derived = static_cast<RangeConstraintMixTimeline *>(base);
	return (spine_range_constraint_mix_timeline) derived;
}

spine_rotate_timeline spine_curve_timeline1_cast_to_rotate_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	RotateTimeline *derived = static_cast<RotateTimeline *>(base);
	return (spine_rotate_timeline) derived;
}

spine_scale_x_timeline spine_curve_timeline1_cast_to_scale_x_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	ScaleXTimeline *derived = static_cast<ScaleXTimeline *>(base);
	return (spine_scale_x_timeline) derived;
}

spine_scale_y_timeline spine_curve_timeline1_cast_to_scale_y_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	ScaleYTimeline *derived = static_cast<ScaleYTimeline *>(base);
	return (spine_scale_y_timeline) derived;
}

spine_shear_x_timeline spine_curve_timeline1_cast_to_shear_x_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	ShearXTimeline *derived = static_cast<ShearXTimeline *>(base);
	return (spine_shear_x_timeline) derived;
}

spine_shear_y_timeline spine_curve_timeline1_cast_to_shear_y_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	ShearYTimeline *derived = static_cast<ShearYTimeline *>(base);
	return (spine_shear_y_timeline) derived;
}

spine_slider_mix_timeline spine_curve_timeline1_cast_to_slider_mix_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	SliderMixTimeline *derived = static_cast<SliderMixTimeline *>(base);
	return (spine_slider_mix_timeline) derived;
}

spine_slider_timeline spine_curve_timeline1_cast_to_slider_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	SliderTimeline *derived = static_cast<SliderTimeline *>(base);
	return (spine_slider_timeline) derived;
}

spine_slot_alpha_timeline spine_curve_timeline1_cast_to_slot_alpha_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	SlotAlphaTimeline *derived = static_cast<SlotAlphaTimeline *>(base);
	return (spine_slot_alpha_timeline) derived;
}

spine_style_timeline1 spine_curve_timeline1_cast_to_style_timeline1(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	StyleTimeline1 *derived = static_cast<StyleTimeline1 *>(base);
	return (spine_style_timeline1) derived;
}

spine_translate_x_timeline spine_curve_timeline1_cast_to_translate_x_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	TranslateXTimeline *derived = static_cast<TranslateXTimeline *>(base);
	return (spine_translate_x_timeline) derived;
}

spine_translate_y_timeline spine_curve_timeline1_cast_to_translate_y_timeline(spine_curve_timeline1 obj) {
	CurveTimeline1 *base = (CurveTimeline1 *) obj;
	TranslateYTimeline *derived = static_cast<TranslateYTimeline *>(base);
	return (spine_translate_y_timeline) derived;
}

spine_alpha_timeline spine_curve_timeline_cast_to_alpha_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	AlphaTimeline *derived = static_cast<AlphaTimeline *>(base);
	return (spine_alpha_timeline) derived;
}

spine_blend_timeline spine_curve_timeline_cast_to_blend_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	BlendTimeline *derived = static_cast<BlendTimeline *>(base);
	return (spine_blend_timeline) derived;
}

spine_bone_timeline1 spine_curve_timeline_cast_to_bone_timeline1(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	BoneTimeline1 *derived = static_cast<BoneTimeline1 *>(base);
	return (spine_bone_timeline1) derived;
}

spine_bone_timeline2 spine_curve_timeline_cast_to_bone_timeline2(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	BoneTimeline2 *derived = static_cast<BoneTimeline2 *>(base);
	return (spine_bone_timeline2) derived;
}

spine_constraint_timeline1 spine_curve_timeline_cast_to_constraint_timeline1(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ConstraintTimeline1 *derived = static_cast<ConstraintTimeline1 *>(base);
	return (spine_constraint_timeline1) derived;
}

spine_curve_timeline1 spine_curve_timeline_cast_to_curve_timeline1(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	CurveTimeline1 *derived = static_cast<CurveTimeline1 *>(base);
	return (spine_curve_timeline1) derived;
}

spine_deform_timeline spine_curve_timeline_cast_to_deform_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	DeformTimeline *derived = static_cast<DeformTimeline *>(base);
	return (spine_deform_timeline) derived;
}

spine_group_alpha_timeline spine_curve_timeline_cast_to_group_alpha_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupAlphaTimeline *derived = static_cast<GroupAlphaTimeline *>(base);
	return (spine_group_alpha_timeline) derived;
}

spine_group_blend_timeline spine_curve_timeline_cast_to_group_blend_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupBlendTimeline *derived = static_cast<GroupBlendTimeline *>(base);
	return (spine_group_blend_timeline) derived;
}

spine_group_clip_timeline spine_curve_timeline_cast_to_group_clip_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupClipTimeline *derived = static_cast<GroupClipTimeline *>(base);
	return (spine_group_clip_timeline) derived;
}

spine_group_rgb2_timeline spine_curve_timeline_cast_to_group_rgb2_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupRGB2Timeline *derived = static_cast<GroupRGB2Timeline *>(base);
	return (spine_group_rgb2_timeline) derived;
}

spine_group_rgba2_timeline spine_curve_timeline_cast_to_group_rgba2_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupRGBA2Timeline *derived = static_cast<GroupRGBA2Timeline *>(base);
	return (spine_group_rgba2_timeline) derived;
}

spine_group_rgba_timeline spine_curve_timeline_cast_to_group_rgba_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupRGBATimeline *derived = static_cast<GroupRGBATimeline *>(base);
	return (spine_group_rgba_timeline) derived;
}

spine_group_rgb_timeline spine_curve_timeline_cast_to_group_rgb_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	GroupRGBTimeline *derived = static_cast<GroupRGBTimeline *>(base);
	return (spine_group_rgb_timeline) derived;
}

spine_ik_constraint_timeline spine_curve_timeline_cast_to_ik_constraint_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	IkConstraintTimeline *derived = static_cast<IkConstraintTimeline *>(base);
	return (spine_ik_constraint_timeline) derived;
}

spine_path_constraint_mix_timeline spine_curve_timeline_cast_to_path_constraint_mix_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PathConstraintMixTimeline *derived = static_cast<PathConstraintMixTimeline *>(base);
	return (spine_path_constraint_mix_timeline) derived;
}

spine_path_constraint_position_timeline spine_curve_timeline_cast_to_path_constraint_position_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PathConstraintPositionTimeline *derived = static_cast<PathConstraintPositionTimeline *>(base);
	return (spine_path_constraint_position_timeline) derived;
}

spine_path_constraint_spacing_timeline spine_curve_timeline_cast_to_path_constraint_spacing_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PathConstraintSpacingTimeline *derived = static_cast<PathConstraintSpacingTimeline *>(base);
	return (spine_path_constraint_spacing_timeline) derived;
}

spine_percent_timeline spine_curve_timeline_cast_to_percent_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PercentTimeline *derived = static_cast<PercentTimeline *>(base);
	return (spine_percent_timeline) derived;
}

spine_physics_constraint_damping_timeline spine_curve_timeline_cast_to_physics_constraint_damping_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintDampingTimeline *derived = static_cast<PhysicsConstraintDampingTimeline *>(base);
	return (spine_physics_constraint_damping_timeline) derived;
}

spine_physics_constraint_gravity_timeline spine_curve_timeline_cast_to_physics_constraint_gravity_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintGravityTimeline *derived = static_cast<PhysicsConstraintGravityTimeline *>(base);
	return (spine_physics_constraint_gravity_timeline) derived;
}

spine_physics_constraint_inertia_timeline spine_curve_timeline_cast_to_physics_constraint_inertia_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintInertiaTimeline *derived = static_cast<PhysicsConstraintInertiaTimeline *>(base);
	return (spine_physics_constraint_inertia_timeline) derived;
}

spine_physics_constraint_mass_timeline spine_curve_timeline_cast_to_physics_constraint_mass_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintMassTimeline *derived = static_cast<PhysicsConstraintMassTimeline *>(base);
	return (spine_physics_constraint_mass_timeline) derived;
}

spine_physics_constraint_mix_timeline spine_curve_timeline_cast_to_physics_constraint_mix_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintMixTimeline *derived = static_cast<PhysicsConstraintMixTimeline *>(base);
	return (spine_physics_constraint_mix_timeline) derived;
}

spine_physics_constraint_strength_timeline spine_curve_timeline_cast_to_physics_constraint_strength_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintStrengthTimeline *derived = static_cast<PhysicsConstraintStrengthTimeline *>(base);
	return (spine_physics_constraint_strength_timeline) derived;
}

spine_physics_constraint_timeline spine_curve_timeline_cast_to_physics_constraint_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintTimeline *derived = static_cast<PhysicsConstraintTimeline *>(base);
	return (spine_physics_constraint_timeline) derived;
}

spine_physics_constraint_wind_timeline spine_curve_timeline_cast_to_physics_constraint_wind_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	PhysicsConstraintWindTimeline *derived = static_cast<PhysicsConstraintWindTimeline *>(base);
	return (spine_physics_constraint_wind_timeline) derived;
}

spine_range_constraint_mix_timeline spine_curve_timeline_cast_to_range_constraint_mix_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RangeConstraintMixTimeline *derived = static_cast<RangeConstraintMixTimeline *>(base);
	return (spine_range_constraint_mix_timeline) derived;
}

spine_range_constraint_timeline spine_curve_timeline_cast_to_range_constraint_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RangeConstraintTimeline *derived = static_cast<RangeConstraintTimeline *>(base);
	return (spine_range_constraint_timeline) derived;
}

spine_rgb2_timeline spine_curve_timeline_cast_to_rgb2_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RGB2Timeline *derived = static_cast<RGB2Timeline *>(base);
	return (spine_rgb2_timeline) derived;
}

spine_rgba2_timeline spine_curve_timeline_cast_to_rgba2_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RGBA2Timeline *derived = static_cast<RGBA2Timeline *>(base);
	return (spine_rgba2_timeline) derived;
}

spine_rgba_timeline spine_curve_timeline_cast_to_rgba_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RGBATimeline *derived = static_cast<RGBATimeline *>(base);
	return (spine_rgba_timeline) derived;
}

spine_rgb_timeline spine_curve_timeline_cast_to_rgb_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RGBTimeline *derived = static_cast<RGBTimeline *>(base);
	return (spine_rgb_timeline) derived;
}

spine_rotate_timeline spine_curve_timeline_cast_to_rotate_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	RotateTimeline *derived = static_cast<RotateTimeline *>(base);
	return (spine_rotate_timeline) derived;
}

spine_scale_timeline spine_curve_timeline_cast_to_scale_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ScaleTimeline *derived = static_cast<ScaleTimeline *>(base);
	return (spine_scale_timeline) derived;
}

spine_scale_x_timeline spine_curve_timeline_cast_to_scale_x_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ScaleXTimeline *derived = static_cast<ScaleXTimeline *>(base);
	return (spine_scale_x_timeline) derived;
}

spine_scale_y_timeline spine_curve_timeline_cast_to_scale_y_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ScaleYTimeline *derived = static_cast<ScaleYTimeline *>(base);
	return (spine_scale_y_timeline) derived;
}

spine_scissor_timeline spine_curve_timeline_cast_to_scissor_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ScissorTimeline *derived = static_cast<ScissorTimeline *>(base);
	return (spine_scissor_timeline) derived;
}

spine_shear_timeline spine_curve_timeline_cast_to_shear_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ShearTimeline *derived = static_cast<ShearTimeline *>(base);
	return (spine_shear_timeline) derived;
}

spine_shear_x_timeline spine_curve_timeline_cast_to_shear_x_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ShearXTimeline *derived = static_cast<ShearXTimeline *>(base);
	return (spine_shear_x_timeline) derived;
}

spine_shear_y_timeline spine_curve_timeline_cast_to_shear_y_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	ShearYTimeline *derived = static_cast<ShearYTimeline *>(base);
	return (spine_shear_y_timeline) derived;
}

spine_slider_mix_timeline spine_curve_timeline_cast_to_slider_mix_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SliderMixTimeline *derived = static_cast<SliderMixTimeline *>(base);
	return (spine_slider_mix_timeline) derived;
}

spine_slider_timeline spine_curve_timeline_cast_to_slider_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SliderTimeline *derived = static_cast<SliderTimeline *>(base);
	return (spine_slider_timeline) derived;
}

spine_slot_alpha_timeline spine_curve_timeline_cast_to_slot_alpha_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SlotAlphaTimeline *derived = static_cast<SlotAlphaTimeline *>(base);
	return (spine_slot_alpha_timeline) derived;
}

spine_slot_blend_timeline spine_curve_timeline_cast_to_slot_blend_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SlotBlendTimeline *derived = static_cast<SlotBlendTimeline *>(base);
	return (spine_slot_blend_timeline) derived;
}

spine_slot_rgb2_timeline spine_curve_timeline_cast_to_slot_rgb2_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SlotRGB2Timeline *derived = static_cast<SlotRGB2Timeline *>(base);
	return (spine_slot_rgb2_timeline) derived;
}

spine_slot_rgba2_timeline spine_curve_timeline_cast_to_slot_rgba2_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SlotRGBA2Timeline *derived = static_cast<SlotRGBA2Timeline *>(base);
	return (spine_slot_rgba2_timeline) derived;
}

spine_slot_rgba_timeline spine_curve_timeline_cast_to_slot_rgba_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SlotRGBATimeline *derived = static_cast<SlotRGBATimeline *>(base);
	return (spine_slot_rgba_timeline) derived;
}

spine_slot_rgb_timeline spine_curve_timeline_cast_to_slot_rgb_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	SlotRGBTimeline *derived = static_cast<SlotRGBTimeline *>(base);
	return (spine_slot_rgb_timeline) derived;
}

spine_style_array_timeline spine_curve_timeline_cast_to_style_array_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	StyleArrayTimeline *derived = static_cast<StyleArrayTimeline *>(base);
	return (spine_style_array_timeline) derived;
}

spine_style_color_timeline spine_curve_timeline_cast_to_style_color_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	StyleColorTimeline *derived = static_cast<StyleColorTimeline *>(base);
	return (spine_style_color_timeline) derived;
}

spine_style_timeline1 spine_curve_timeline_cast_to_style_timeline1(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	StyleTimeline1 *derived = static_cast<StyleTimeline1 *>(base);
	return (spine_style_timeline1) derived;
}

spine_transform_constraint_timeline spine_curve_timeline_cast_to_transform_constraint_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	TransformConstraintTimeline *derived = static_cast<TransformConstraintTimeline *>(base);
	return (spine_transform_constraint_timeline) derived;
}

spine_translate_timeline spine_curve_timeline_cast_to_translate_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	TranslateTimeline *derived = static_cast<TranslateTimeline *>(base);
	return (spine_translate_timeline) derived;
}

spine_translate_x_timeline spine_curve_timeline_cast_to_translate_x_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	TranslateXTimeline *derived = static_cast<TranslateXTimeline *>(base);
	return (spine_translate_x_timeline) derived;
}

spine_translate_y_timeline spine_curve_timeline_cast_to_translate_y_timeline(spine_curve_timeline obj) {
	CurveTimeline *base = (CurveTimeline *) obj;
	TranslateYTimeline *derived = static_cast<TranslateYTimeline *>(base);
	return (spine_translate_y_timeline) derived;
}

spine_alpha_timeline spine_timeline_cast_to_alpha_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	AlphaTimeline *derived = static_cast<AlphaTimeline *>(base);
	return (spine_alpha_timeline) derived;
}

spine_attachment_timeline spine_timeline_cast_to_attachment_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	AttachmentTimeline *derived = static_cast<AttachmentTimeline *>(base);
	return (spine_attachment_timeline) derived;
}

spine_blend_timeline spine_timeline_cast_to_blend_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	BlendTimeline *derived = static_cast<BlendTimeline *>(base);
	return (spine_blend_timeline) derived;
}

spine_bone_timeline1 spine_timeline_cast_to_bone_timeline1(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	BoneTimeline1 *derived = static_cast<BoneTimeline1 *>(base);
	return (spine_bone_timeline1) derived;
}

spine_bone_timeline2 spine_timeline_cast_to_bone_timeline2(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	BoneTimeline2 *derived = static_cast<BoneTimeline2 *>(base);
	return (spine_bone_timeline2) derived;
}

spine_constraint_timeline1 spine_timeline_cast_to_constraint_timeline1(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ConstraintTimeline1 *derived = static_cast<ConstraintTimeline1 *>(base);
	return (spine_constraint_timeline1) derived;
}

spine_curve_timeline spine_timeline_cast_to_curve_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	CurveTimeline *derived = static_cast<CurveTimeline *>(base);
	return (spine_curve_timeline) derived;
}

spine_curve_timeline1 spine_timeline_cast_to_curve_timeline1(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	CurveTimeline1 *derived = static_cast<CurveTimeline1 *>(base);
	return (spine_curve_timeline1) derived;
}

spine_deform_timeline spine_timeline_cast_to_deform_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	DeformTimeline *derived = static_cast<DeformTimeline *>(base);
	return (spine_deform_timeline) derived;
}

spine_draw_order_folder_timeline spine_timeline_cast_to_draw_order_folder_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	DrawOrderFolderTimeline *derived = static_cast<DrawOrderFolderTimeline *>(base);
	return (spine_draw_order_folder_timeline) derived;
}

spine_draw_order_timeline spine_timeline_cast_to_draw_order_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	DrawOrderTimeline *derived = static_cast<DrawOrderTimeline *>(base);
	return (spine_draw_order_timeline) derived;
}

spine_event_timeline spine_timeline_cast_to_event_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	EventTimeline *derived = static_cast<EventTimeline *>(base);
	return (spine_event_timeline) derived;
}

spine_group_alpha_timeline spine_timeline_cast_to_group_alpha_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupAlphaTimeline *derived = static_cast<GroupAlphaTimeline *>(base);
	return (spine_group_alpha_timeline) derived;
}

spine_group_blend_timeline spine_timeline_cast_to_group_blend_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupBlendTimeline *derived = static_cast<GroupBlendTimeline *>(base);
	return (spine_group_blend_timeline) derived;
}

spine_group_clip_timeline spine_timeline_cast_to_group_clip_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupClipTimeline *derived = static_cast<GroupClipTimeline *>(base);
	return (spine_group_clip_timeline) derived;
}

spine_group_rgb2_timeline spine_timeline_cast_to_group_rgb2_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupRGB2Timeline *derived = static_cast<GroupRGB2Timeline *>(base);
	return (spine_group_rgb2_timeline) derived;
}

spine_group_rgba2_timeline spine_timeline_cast_to_group_rgba2_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupRGBA2Timeline *derived = static_cast<GroupRGBA2Timeline *>(base);
	return (spine_group_rgba2_timeline) derived;
}

spine_group_rgba_timeline spine_timeline_cast_to_group_rgba_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupRGBATimeline *derived = static_cast<GroupRGBATimeline *>(base);
	return (spine_group_rgba_timeline) derived;
}

spine_group_rgb_timeline spine_timeline_cast_to_group_rgb_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	GroupRGBTimeline *derived = static_cast<GroupRGBTimeline *>(base);
	return (spine_group_rgb_timeline) derived;
}

spine_ik_constraint_timeline spine_timeline_cast_to_ik_constraint_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	IkConstraintTimeline *derived = static_cast<IkConstraintTimeline *>(base);
	return (spine_ik_constraint_timeline) derived;
}

spine_inherit_timeline spine_timeline_cast_to_inherit_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	InheritTimeline *derived = static_cast<InheritTimeline *>(base);
	return (spine_inherit_timeline) derived;
}

spine_path_constraint_mix_timeline spine_timeline_cast_to_path_constraint_mix_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PathConstraintMixTimeline *derived = static_cast<PathConstraintMixTimeline *>(base);
	return (spine_path_constraint_mix_timeline) derived;
}

spine_path_constraint_position_timeline spine_timeline_cast_to_path_constraint_position_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PathConstraintPositionTimeline *derived = static_cast<PathConstraintPositionTimeline *>(base);
	return (spine_path_constraint_position_timeline) derived;
}

spine_path_constraint_spacing_timeline spine_timeline_cast_to_path_constraint_spacing_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PathConstraintSpacingTimeline *derived = static_cast<PathConstraintSpacingTimeline *>(base);
	return (spine_path_constraint_spacing_timeline) derived;
}

spine_percent_timeline spine_timeline_cast_to_percent_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PercentTimeline *derived = static_cast<PercentTimeline *>(base);
	return (spine_percent_timeline) derived;
}

spine_physics_constraint_damping_timeline spine_timeline_cast_to_physics_constraint_damping_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintDampingTimeline *derived = static_cast<PhysicsConstraintDampingTimeline *>(base);
	return (spine_physics_constraint_damping_timeline) derived;
}

spine_physics_constraint_gravity_timeline spine_timeline_cast_to_physics_constraint_gravity_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintGravityTimeline *derived = static_cast<PhysicsConstraintGravityTimeline *>(base);
	return (spine_physics_constraint_gravity_timeline) derived;
}

spine_physics_constraint_inertia_timeline spine_timeline_cast_to_physics_constraint_inertia_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintInertiaTimeline *derived = static_cast<PhysicsConstraintInertiaTimeline *>(base);
	return (spine_physics_constraint_inertia_timeline) derived;
}

spine_physics_constraint_mass_timeline spine_timeline_cast_to_physics_constraint_mass_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintMassTimeline *derived = static_cast<PhysicsConstraintMassTimeline *>(base);
	return (spine_physics_constraint_mass_timeline) derived;
}

spine_physics_constraint_mix_timeline spine_timeline_cast_to_physics_constraint_mix_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintMixTimeline *derived = static_cast<PhysicsConstraintMixTimeline *>(base);
	return (spine_physics_constraint_mix_timeline) derived;
}

spine_physics_constraint_reset_timeline spine_timeline_cast_to_physics_constraint_reset_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintResetTimeline *derived = static_cast<PhysicsConstraintResetTimeline *>(base);
	return (spine_physics_constraint_reset_timeline) derived;
}

spine_physics_constraint_strength_timeline spine_timeline_cast_to_physics_constraint_strength_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintStrengthTimeline *derived = static_cast<PhysicsConstraintStrengthTimeline *>(base);
	return (spine_physics_constraint_strength_timeline) derived;
}

spine_physics_constraint_timeline spine_timeline_cast_to_physics_constraint_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintTimeline *derived = static_cast<PhysicsConstraintTimeline *>(base);
	return (spine_physics_constraint_timeline) derived;
}

spine_physics_constraint_wind_timeline spine_timeline_cast_to_physics_constraint_wind_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	PhysicsConstraintWindTimeline *derived = static_cast<PhysicsConstraintWindTimeline *>(base);
	return (spine_physics_constraint_wind_timeline) derived;
}

spine_range_constraint_mix_timeline spine_timeline_cast_to_range_constraint_mix_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RangeConstraintMixTimeline *derived = static_cast<RangeConstraintMixTimeline *>(base);
	return (spine_range_constraint_mix_timeline) derived;
}

spine_range_constraint_timeline spine_timeline_cast_to_range_constraint_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RangeConstraintTimeline *derived = static_cast<RangeConstraintTimeline *>(base);
	return (spine_range_constraint_timeline) derived;
}

spine_rgb2_timeline spine_timeline_cast_to_rgb2_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RGB2Timeline *derived = static_cast<RGB2Timeline *>(base);
	return (spine_rgb2_timeline) derived;
}

spine_rgba2_timeline spine_timeline_cast_to_rgba2_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RGBA2Timeline *derived = static_cast<RGBA2Timeline *>(base);
	return (spine_rgba2_timeline) derived;
}

spine_rgba_timeline spine_timeline_cast_to_rgba_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RGBATimeline *derived = static_cast<RGBATimeline *>(base);
	return (spine_rgba_timeline) derived;
}

spine_rgb_timeline spine_timeline_cast_to_rgb_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RGBTimeline *derived = static_cast<RGBTimeline *>(base);
	return (spine_rgb_timeline) derived;
}

spine_rotate_timeline spine_timeline_cast_to_rotate_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	RotateTimeline *derived = static_cast<RotateTimeline *>(base);
	return (spine_rotate_timeline) derived;
}

spine_scale_timeline spine_timeline_cast_to_scale_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ScaleTimeline *derived = static_cast<ScaleTimeline *>(base);
	return (spine_scale_timeline) derived;
}

spine_scale_x_timeline spine_timeline_cast_to_scale_x_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ScaleXTimeline *derived = static_cast<ScaleXTimeline *>(base);
	return (spine_scale_x_timeline) derived;
}

spine_scale_y_timeline spine_timeline_cast_to_scale_y_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ScaleYTimeline *derived = static_cast<ScaleYTimeline *>(base);
	return (spine_scale_y_timeline) derived;
}

spine_scissor_timeline spine_timeline_cast_to_scissor_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ScissorTimeline *derived = static_cast<ScissorTimeline *>(base);
	return (spine_scissor_timeline) derived;
}

spine_sequence_timeline spine_timeline_cast_to_sequence_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SequenceTimeline *derived = static_cast<SequenceTimeline *>(base);
	return (spine_sequence_timeline) derived;
}

spine_shear_timeline spine_timeline_cast_to_shear_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ShearTimeline *derived = static_cast<ShearTimeline *>(base);
	return (spine_shear_timeline) derived;
}

spine_shear_x_timeline spine_timeline_cast_to_shear_x_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ShearXTimeline *derived = static_cast<ShearXTimeline *>(base);
	return (spine_shear_x_timeline) derived;
}

spine_shear_y_timeline spine_timeline_cast_to_shear_y_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	ShearYTimeline *derived = static_cast<ShearYTimeline *>(base);
	return (spine_shear_y_timeline) derived;
}

spine_slider_mix_timeline spine_timeline_cast_to_slider_mix_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SliderMixTimeline *derived = static_cast<SliderMixTimeline *>(base);
	return (spine_slider_mix_timeline) derived;
}

spine_slider_timeline spine_timeline_cast_to_slider_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SliderTimeline *derived = static_cast<SliderTimeline *>(base);
	return (spine_slider_timeline) derived;
}

spine_slot_alpha_timeline spine_timeline_cast_to_slot_alpha_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SlotAlphaTimeline *derived = static_cast<SlotAlphaTimeline *>(base);
	return (spine_slot_alpha_timeline) derived;
}

spine_slot_blend_timeline spine_timeline_cast_to_slot_blend_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SlotBlendTimeline *derived = static_cast<SlotBlendTimeline *>(base);
	return (spine_slot_blend_timeline) derived;
}

spine_slot_rgb2_timeline spine_timeline_cast_to_slot_rgb2_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SlotRGB2Timeline *derived = static_cast<SlotRGB2Timeline *>(base);
	return (spine_slot_rgb2_timeline) derived;
}

spine_slot_rgba2_timeline spine_timeline_cast_to_slot_rgba2_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SlotRGBA2Timeline *derived = static_cast<SlotRGBA2Timeline *>(base);
	return (spine_slot_rgba2_timeline) derived;
}

spine_slot_rgba_timeline spine_timeline_cast_to_slot_rgba_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SlotRGBATimeline *derived = static_cast<SlotRGBATimeline *>(base);
	return (spine_slot_rgba_timeline) derived;
}

spine_slot_rgb_timeline spine_timeline_cast_to_slot_rgb_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	SlotRGBTimeline *derived = static_cast<SlotRGBTimeline *>(base);
	return (spine_slot_rgb_timeline) derived;
}

spine_style_array_timeline spine_timeline_cast_to_style_array_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	StyleArrayTimeline *derived = static_cast<StyleArrayTimeline *>(base);
	return (spine_style_array_timeline) derived;
}

spine_style_bool_timeline spine_timeline_cast_to_style_bool_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	StyleBoolTimeline *derived = static_cast<StyleBoolTimeline *>(base);
	return (spine_style_bool_timeline) derived;
}

spine_style_color_timeline spine_timeline_cast_to_style_color_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	StyleColorTimeline *derived = static_cast<StyleColorTimeline *>(base);
	return (spine_style_color_timeline) derived;
}

spine_style_sequence_timeline spine_timeline_cast_to_style_sequence_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	StyleSequenceTimeline *derived = static_cast<StyleSequenceTimeline *>(base);
	return (spine_style_sequence_timeline) derived;
}

spine_style_timeline1 spine_timeline_cast_to_style_timeline1(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	StyleTimeline1 *derived = static_cast<StyleTimeline1 *>(base);
	return (spine_style_timeline1) derived;
}

spine_transform_constraint_timeline spine_timeline_cast_to_transform_constraint_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	TransformConstraintTimeline *derived = static_cast<TransformConstraintTimeline *>(base);
	return (spine_transform_constraint_timeline) derived;
}

spine_translate_timeline spine_timeline_cast_to_translate_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	TranslateTimeline *derived = static_cast<TranslateTimeline *>(base);
	return (spine_translate_timeline) derived;
}

spine_translate_x_timeline spine_timeline_cast_to_translate_x_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	TranslateXTimeline *derived = static_cast<TranslateXTimeline *>(base);
	return (spine_translate_x_timeline) derived;
}

spine_translate_y_timeline spine_timeline_cast_to_translate_y_timeline(spine_timeline obj) {
	Timeline *base = (Timeline *) obj;
	TranslateYTimeline *derived = static_cast<TranslateYTimeline *>(base);
	return (spine_translate_y_timeline) derived;
}

spine_atlas_region spine_texture_region_cast_to_atlas_region(spine_texture_region obj) {
	TextureRegion *base = (TextureRegion *) obj;
	AtlasRegion *derived = static_cast<AtlasRegion *>(base);
	return (spine_atlas_region) derived;
}

spine_attachment_loader_atlas spine_attachment_loader_base_cast_to_attachment_loader_atlas(spine_attachment_loader_base obj) {
	AttachmentLoaderBase *base = (AttachmentLoaderBase *) obj;
	AttachmentLoaderAtlas *derived = static_cast<AttachmentLoaderAtlas *>(base);
	return (spine_attachment_loader_atlas) derived;
}

spine_attachment_loader_atlas spine_attachment_loader_cast_to_attachment_loader_atlas(spine_attachment_loader obj) {
	AttachmentLoader *base = (AttachmentLoader *) obj;
	AttachmentLoaderAtlas *derived = static_cast<AttachmentLoaderAtlas *>(base);
	return (spine_attachment_loader_atlas) derived;
}

spine_attachment_loader_base spine_attachment_loader_cast_to_attachment_loader_base(spine_attachment_loader obj) {
	AttachmentLoader *base = (AttachmentLoader *) obj;
	AttachmentLoaderBase *derived = static_cast<AttachmentLoaderBase *>(base);
	return (spine_attachment_loader_base) derived;
}

spine_attachment_loader_null spine_attachment_loader_cast_to_attachment_loader_null(spine_attachment_loader obj) {
	AttachmentLoader *base = (AttachmentLoader *) obj;
	AttachmentLoaderNull *derived = static_cast<AttachmentLoaderNull *>(base);
	return (spine_attachment_loader_null) derived;
}

spine_attachment_timeline spine_slot_timeline_cast_to_attachment_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	AttachmentTimeline *derived = static_cast<AttachmentTimeline *>(base);
	return (spine_attachment_timeline) derived;
}

spine_deform_timeline spine_slot_timeline_cast_to_deform_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	DeformTimeline *derived = static_cast<DeformTimeline *>(base);
	return (spine_deform_timeline) derived;
}

spine_scissor_timeline spine_slot_timeline_cast_to_scissor_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	ScissorTimeline *derived = static_cast<ScissorTimeline *>(base);
	return (spine_scissor_timeline) derived;
}

spine_sequence_timeline spine_slot_timeline_cast_to_sequence_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SequenceTimeline *derived = static_cast<SequenceTimeline *>(base);
	return (spine_sequence_timeline) derived;
}

spine_slot_alpha_timeline spine_slot_timeline_cast_to_slot_alpha_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SlotAlphaTimeline *derived = static_cast<SlotAlphaTimeline *>(base);
	return (spine_slot_alpha_timeline) derived;
}

spine_slot_blend_timeline spine_slot_timeline_cast_to_slot_blend_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SlotBlendTimeline *derived = static_cast<SlotBlendTimeline *>(base);
	return (spine_slot_blend_timeline) derived;
}

spine_slot_rgb2_timeline spine_slot_timeline_cast_to_slot_rgb2_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SlotRGB2Timeline *derived = static_cast<SlotRGB2Timeline *>(base);
	return (spine_slot_rgb2_timeline) derived;
}

spine_slot_rgba2_timeline spine_slot_timeline_cast_to_slot_rgba2_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SlotRGBA2Timeline *derived = static_cast<SlotRGBA2Timeline *>(base);
	return (spine_slot_rgba2_timeline) derived;
}

spine_slot_rgba_timeline spine_slot_timeline_cast_to_slot_rgba_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SlotRGBATimeline *derived = static_cast<SlotRGBATimeline *>(base);
	return (spine_slot_rgba_timeline) derived;
}

spine_slot_rgb_timeline spine_slot_timeline_cast_to_slot_rgb_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	SlotRGBTimeline *derived = static_cast<SlotRGBTimeline *>(base);
	return (spine_slot_rgb_timeline) derived;
}

spine_style_array_timeline spine_slot_timeline_cast_to_style_array_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	StyleArrayTimeline *derived = static_cast<StyleArrayTimeline *>(base);
	return (spine_style_array_timeline) derived;
}

spine_style_bool_timeline spine_slot_timeline_cast_to_style_bool_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	StyleBoolTimeline *derived = static_cast<StyleBoolTimeline *>(base);
	return (spine_style_bool_timeline) derived;
}

spine_style_color_timeline spine_slot_timeline_cast_to_style_color_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	StyleColorTimeline *derived = static_cast<StyleColorTimeline *>(base);
	return (spine_style_color_timeline) derived;
}

spine_style_sequence_timeline spine_slot_timeline_cast_to_style_sequence_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	StyleSequenceTimeline *derived = static_cast<StyleSequenceTimeline *>(base);
	return (spine_style_sequence_timeline) derived;
}

spine_style_timeline spine_slot_timeline_cast_to_style_timeline(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	StyleTimeline *derived = static_cast<StyleTimeline *>(base);
	return (spine_style_timeline) derived;
}

spine_style_timeline1 spine_slot_timeline_cast_to_style_timeline1(spine_slot_timeline obj) {
	SlotTimeline *base = (SlotTimeline *) obj;
	StyleTimeline1 *derived = static_cast<StyleTimeline1 *>(base);
	return (spine_style_timeline1) derived;
}

spine_bone spine_posed_cast_to_bone(spine_posed obj) {
	Posed *base = (Posed *) obj;
	Bone *derived = static_cast<Bone *>(base);
	return (spine_bone) derived;
}

spine_group spine_posed_cast_to_group(spine_posed obj) {
	Posed *base = (Posed *) obj;
	Group *derived = static_cast<Group *>(base);
	return (spine_group) derived;
}

spine_ik_constraint spine_posed_cast_to_ik_constraint(spine_posed obj) {
	Posed *base = (Posed *) obj;
	IkConstraint *derived = static_cast<IkConstraint *>(base);
	return (spine_ik_constraint) derived;
}

spine_ik_constraint_base spine_posed_cast_to_ik_constraint_base(spine_posed obj) {
	Posed *base = (Posed *) obj;
	IkConstraintBase *derived = static_cast<IkConstraintBase *>(base);
	return (spine_ik_constraint_base) derived;
}

spine_path_constraint spine_posed_cast_to_path_constraint(spine_posed obj) {
	Posed *base = (Posed *) obj;
	PathConstraint *derived = static_cast<PathConstraint *>(base);
	return (spine_path_constraint) derived;
}

spine_path_constraint_base spine_posed_cast_to_path_constraint_base(spine_posed obj) {
	Posed *base = (Posed *) obj;
	PathConstraintBase *derived = static_cast<PathConstraintBase *>(base);
	return (spine_path_constraint_base) derived;
}

spine_physics_constraint spine_posed_cast_to_physics_constraint(spine_posed obj) {
	Posed *base = (Posed *) obj;
	PhysicsConstraint *derived = static_cast<PhysicsConstraint *>(base);
	return (spine_physics_constraint) derived;
}

spine_physics_constraint_base spine_posed_cast_to_physics_constraint_base(spine_posed obj) {
	Posed *base = (Posed *) obj;
	PhysicsConstraintBase *derived = static_cast<PhysicsConstraintBase *>(base);
	return (spine_physics_constraint_base) derived;
}

spine_range_constraint spine_posed_cast_to_range_constraint(spine_posed obj) {
	Posed *base = (Posed *) obj;
	RangeConstraint *derived = static_cast<RangeConstraint *>(base);
	return (spine_range_constraint) derived;
}

spine_range_constraint_base spine_posed_cast_to_range_constraint_base(spine_posed obj) {
	Posed *base = (Posed *) obj;
	RangeConstraintBase *derived = static_cast<RangeConstraintBase *>(base);
	return (spine_range_constraint_base) derived;
}

spine_slider spine_posed_cast_to_slider(spine_posed obj) {
	Posed *base = (Posed *) obj;
	Slider *derived = static_cast<Slider *>(base);
	return (spine_slider) derived;
}

spine_slider_base spine_posed_cast_to_slider_base(spine_posed obj) {
	Posed *base = (Posed *) obj;
	SliderBase *derived = static_cast<SliderBase *>(base);
	return (spine_slider_base) derived;
}

spine_slot spine_posed_cast_to_slot(spine_posed obj) {
	Posed *base = (Posed *) obj;
	Slot *derived = static_cast<Slot *>(base);
	return (spine_slot) derived;
}

spine_transform_constraint spine_posed_cast_to_transform_constraint(spine_posed obj) {
	Posed *base = (Posed *) obj;
	TransformConstraint *derived = static_cast<TransformConstraint *>(base);
	return (spine_transform_constraint) derived;
}

spine_transform_constraint_base spine_posed_cast_to_transform_constraint_base(spine_posed obj) {
	Posed *base = (Posed *) obj;
	TransformConstraintBase *derived = static_cast<TransformConstraintBase *>(base);
	return (spine_transform_constraint_base) derived;
}

spine_bone spine_posed_active_cast_to_bone(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	Bone *derived = static_cast<Bone *>(base);
	return (spine_bone) derived;
}

spine_ik_constraint spine_posed_active_cast_to_ik_constraint(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	IkConstraint *derived = static_cast<IkConstraint *>(base);
	return (spine_ik_constraint) derived;
}

spine_ik_constraint_base spine_posed_active_cast_to_ik_constraint_base(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	IkConstraintBase *derived = static_cast<IkConstraintBase *>(base);
	return (spine_ik_constraint_base) derived;
}

spine_path_constraint spine_posed_active_cast_to_path_constraint(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	PathConstraint *derived = static_cast<PathConstraint *>(base);
	return (spine_path_constraint) derived;
}

spine_path_constraint_base spine_posed_active_cast_to_path_constraint_base(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	PathConstraintBase *derived = static_cast<PathConstraintBase *>(base);
	return (spine_path_constraint_base) derived;
}

spine_physics_constraint spine_posed_active_cast_to_physics_constraint(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	PhysicsConstraint *derived = static_cast<PhysicsConstraint *>(base);
	return (spine_physics_constraint) derived;
}

spine_physics_constraint_base spine_posed_active_cast_to_physics_constraint_base(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	PhysicsConstraintBase *derived = static_cast<PhysicsConstraintBase *>(base);
	return (spine_physics_constraint_base) derived;
}

spine_range_constraint spine_posed_active_cast_to_range_constraint(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	RangeConstraint *derived = static_cast<RangeConstraint *>(base);
	return (spine_range_constraint) derived;
}

spine_range_constraint_base spine_posed_active_cast_to_range_constraint_base(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	RangeConstraintBase *derived = static_cast<RangeConstraintBase *>(base);
	return (spine_range_constraint_base) derived;
}

spine_slider spine_posed_active_cast_to_slider(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	Slider *derived = static_cast<Slider *>(base);
	return (spine_slider) derived;
}

spine_slider_base spine_posed_active_cast_to_slider_base(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	SliderBase *derived = static_cast<SliderBase *>(base);
	return (spine_slider_base) derived;
}

spine_transform_constraint spine_posed_active_cast_to_transform_constraint(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	TransformConstraint *derived = static_cast<TransformConstraint *>(base);
	return (spine_transform_constraint) derived;
}

spine_transform_constraint_base spine_posed_active_cast_to_transform_constraint_base(spine_posed_active obj) {
	PosedActive *base = (PosedActive *) obj;
	TransformConstraintBase *derived = static_cast<TransformConstraintBase *>(base);
	return (spine_transform_constraint_base) derived;
}

spine_bone_data spine_posed_data_cast_to_bone_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	BoneData *derived = static_cast<BoneData *>(base);
	return (spine_bone_data) derived;
}

spine_group_data spine_posed_data_cast_to_group_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	GroupData *derived = static_cast<GroupData *>(base);
	return (spine_group_data) derived;
}

spine_ik_constraint_data spine_posed_data_cast_to_ik_constraint_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	IkConstraintData *derived = static_cast<IkConstraintData *>(base);
	return (spine_ik_constraint_data) derived;
}

spine_path_constraint_data spine_posed_data_cast_to_path_constraint_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	PathConstraintData *derived = static_cast<PathConstraintData *>(base);
	return (spine_path_constraint_data) derived;
}

spine_physics_constraint_data spine_posed_data_cast_to_physics_constraint_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	PhysicsConstraintData *derived = static_cast<PhysicsConstraintData *>(base);
	return (spine_physics_constraint_data) derived;
}

spine_range_constraint_data spine_posed_data_cast_to_range_constraint_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	RangeConstraintData *derived = static_cast<RangeConstraintData *>(base);
	return (spine_range_constraint_data) derived;
}

spine_slider_data spine_posed_data_cast_to_slider_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	SliderData *derived = static_cast<SliderData *>(base);
	return (spine_slider_data) derived;
}

spine_slot_data spine_posed_data_cast_to_slot_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	SlotData *derived = static_cast<SlotData *>(base);
	return (spine_slot_data) derived;
}

spine_transform_constraint_data spine_posed_data_cast_to_transform_constraint_data(spine_posed_data obj) {
	PosedData *base = (PosedData *) obj;
	TransformConstraintData *derived = static_cast<TransformConstraintData *>(base);
	return (spine_transform_constraint_data) derived;
}

spine_bone_pose spine_bone_local_cast_to_bone_pose(spine_bone_local obj) {
	BoneLocal *base = (BoneLocal *) obj;
	BonePose *derived = static_cast<BonePose *>(base);
	return (spine_bone_pose) derived;
}

spine_bone_timeline1 spine_bone_timeline_cast_to_bone_timeline1(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	BoneTimeline1 *derived = static_cast<BoneTimeline1 *>(base);
	return (spine_bone_timeline1) derived;
}

spine_bone_timeline2 spine_bone_timeline_cast_to_bone_timeline2(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	BoneTimeline2 *derived = static_cast<BoneTimeline2 *>(base);
	return (spine_bone_timeline2) derived;
}

spine_inherit_timeline spine_bone_timeline_cast_to_inherit_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	InheritTimeline *derived = static_cast<InheritTimeline *>(base);
	return (spine_inherit_timeline) derived;
}

spine_rotate_timeline spine_bone_timeline_cast_to_rotate_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	RotateTimeline *derived = static_cast<RotateTimeline *>(base);
	return (spine_rotate_timeline) derived;
}

spine_scale_timeline spine_bone_timeline_cast_to_scale_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	ScaleTimeline *derived = static_cast<ScaleTimeline *>(base);
	return (spine_scale_timeline) derived;
}

spine_scale_x_timeline spine_bone_timeline_cast_to_scale_x_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	ScaleXTimeline *derived = static_cast<ScaleXTimeline *>(base);
	return (spine_scale_x_timeline) derived;
}

spine_scale_y_timeline spine_bone_timeline_cast_to_scale_y_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	ScaleYTimeline *derived = static_cast<ScaleYTimeline *>(base);
	return (spine_scale_y_timeline) derived;
}

spine_shear_timeline spine_bone_timeline_cast_to_shear_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	ShearTimeline *derived = static_cast<ShearTimeline *>(base);
	return (spine_shear_timeline) derived;
}

spine_shear_x_timeline spine_bone_timeline_cast_to_shear_x_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	ShearXTimeline *derived = static_cast<ShearXTimeline *>(base);
	return (spine_shear_x_timeline) derived;
}

spine_shear_y_timeline spine_bone_timeline_cast_to_shear_y_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	ShearYTimeline *derived = static_cast<ShearYTimeline *>(base);
	return (spine_shear_y_timeline) derived;
}

spine_translate_timeline spine_bone_timeline_cast_to_translate_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	TranslateTimeline *derived = static_cast<TranslateTimeline *>(base);
	return (spine_translate_timeline) derived;
}

spine_translate_x_timeline spine_bone_timeline_cast_to_translate_x_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	TranslateXTimeline *derived = static_cast<TranslateXTimeline *>(base);
	return (spine_translate_x_timeline) derived;
}

spine_translate_y_timeline spine_bone_timeline_cast_to_translate_y_timeline(spine_bone_timeline obj) {
	BoneTimeline *base = (BoneTimeline *) obj;
	TranslateYTimeline *derived = static_cast<TranslateYTimeline *>(base);
	return (spine_translate_y_timeline) derived;
}

spine_bounding_box_attachment spine_vertex_attachment_cast_to_bounding_box_attachment(spine_vertex_attachment obj) {
	VertexAttachment *base = (VertexAttachment *) obj;
	BoundingBoxAttachment *derived = static_cast<BoundingBoxAttachment *>(base);
	return (spine_bounding_box_attachment) derived;
}

spine_clipping_attachment spine_vertex_attachment_cast_to_clipping_attachment(spine_vertex_attachment obj) {
	VertexAttachment *base = (VertexAttachment *) obj;
	ClippingAttachment *derived = static_cast<ClippingAttachment *>(base);
	return (spine_clipping_attachment) derived;
}

spine_mesh_attachment spine_vertex_attachment_cast_to_mesh_attachment(spine_vertex_attachment obj) {
	VertexAttachment *base = (VertexAttachment *) obj;
	MeshAttachment *derived = static_cast<MeshAttachment *>(base);
	return (spine_mesh_attachment) derived;
}

spine_path_attachment spine_vertex_attachment_cast_to_path_attachment(spine_vertex_attachment obj) {
	VertexAttachment *base = (VertexAttachment *) obj;
	PathAttachment *derived = static_cast<PathAttachment *>(base);
	return (spine_path_attachment) derived;
}

spine_shape_attachment spine_vertex_attachment_cast_to_shape_attachment(spine_vertex_attachment obj) {
	VertexAttachment *base = (VertexAttachment *) obj;
	ShapeAttachment *derived = static_cast<ShapeAttachment *>(base);
	return (spine_shape_attachment) derived;
}

spine_bounding_box_attachment spine_attachment_cast_to_bounding_box_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	BoundingBoxAttachment *derived = static_cast<BoundingBoxAttachment *>(base);
	return (spine_bounding_box_attachment) derived;
}

spine_clipping_attachment spine_attachment_cast_to_clipping_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	ClippingAttachment *derived = static_cast<ClippingAttachment *>(base);
	return (spine_clipping_attachment) derived;
}

spine_mesh_attachment spine_attachment_cast_to_mesh_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	MeshAttachment *derived = static_cast<MeshAttachment *>(base);
	return (spine_mesh_attachment) derived;
}

spine_path_attachment spine_attachment_cast_to_path_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	PathAttachment *derived = static_cast<PathAttachment *>(base);
	return (spine_path_attachment) derived;
}

spine_point_attachment spine_attachment_cast_to_point_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	PointAttachment *derived = static_cast<PointAttachment *>(base);
	return (spine_point_attachment) derived;
}

spine_region_attachment spine_attachment_cast_to_region_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	RegionAttachment *derived = static_cast<RegionAttachment *>(base);
	return (spine_region_attachment) derived;
}

spine_scissor_attachment spine_attachment_cast_to_scissor_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	ScissorAttachment *derived = static_cast<ScissorAttachment *>(base);
	return (spine_scissor_attachment) derived;
}

spine_shape_attachment spine_attachment_cast_to_shape_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	ShapeAttachment *derived = static_cast<ShapeAttachment *>(base);
	return (spine_shape_attachment) derived;
}

spine_vertex_attachment spine_attachment_cast_to_vertex_attachment(spine_attachment obj) {
	Attachment *base = (Attachment *) obj;
	VertexAttachment *derived = static_cast<VertexAttachment *>(base);
	return (spine_vertex_attachment) derived;
}

spine_constraint_timeline1 spine_constraint_timeline_cast_to_constraint_timeline1(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	ConstraintTimeline1 *derived = static_cast<ConstraintTimeline1 *>(base);
	return (spine_constraint_timeline1) derived;
}

spine_ik_constraint_timeline spine_constraint_timeline_cast_to_ik_constraint_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	IkConstraintTimeline *derived = static_cast<IkConstraintTimeline *>(base);
	return (spine_ik_constraint_timeline) derived;
}

spine_path_constraint_mix_timeline spine_constraint_timeline_cast_to_path_constraint_mix_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PathConstraintMixTimeline *derived = static_cast<PathConstraintMixTimeline *>(base);
	return (spine_path_constraint_mix_timeline) derived;
}

spine_path_constraint_position_timeline spine_constraint_timeline_cast_to_path_constraint_position_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PathConstraintPositionTimeline *derived = static_cast<PathConstraintPositionTimeline *>(base);
	return (spine_path_constraint_position_timeline) derived;
}

spine_path_constraint_spacing_timeline spine_constraint_timeline_cast_to_path_constraint_spacing_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PathConstraintSpacingTimeline *derived = static_cast<PathConstraintSpacingTimeline *>(base);
	return (spine_path_constraint_spacing_timeline) derived;
}

spine_physics_constraint_damping_timeline spine_constraint_timeline_cast_to_physics_constraint_damping_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintDampingTimeline *derived = static_cast<PhysicsConstraintDampingTimeline *>(base);
	return (spine_physics_constraint_damping_timeline) derived;
}

spine_physics_constraint_gravity_timeline spine_constraint_timeline_cast_to_physics_constraint_gravity_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintGravityTimeline *derived = static_cast<PhysicsConstraintGravityTimeline *>(base);
	return (spine_physics_constraint_gravity_timeline) derived;
}

spine_physics_constraint_inertia_timeline spine_constraint_timeline_cast_to_physics_constraint_inertia_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintInertiaTimeline *derived = static_cast<PhysicsConstraintInertiaTimeline *>(base);
	return (spine_physics_constraint_inertia_timeline) derived;
}

spine_physics_constraint_mass_timeline spine_constraint_timeline_cast_to_physics_constraint_mass_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintMassTimeline *derived = static_cast<PhysicsConstraintMassTimeline *>(base);
	return (spine_physics_constraint_mass_timeline) derived;
}

spine_physics_constraint_mix_timeline spine_constraint_timeline_cast_to_physics_constraint_mix_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintMixTimeline *derived = static_cast<PhysicsConstraintMixTimeline *>(base);
	return (spine_physics_constraint_mix_timeline) derived;
}

spine_physics_constraint_reset_timeline spine_constraint_timeline_cast_to_physics_constraint_reset_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintResetTimeline *derived = static_cast<PhysicsConstraintResetTimeline *>(base);
	return (spine_physics_constraint_reset_timeline) derived;
}

spine_physics_constraint_strength_timeline spine_constraint_timeline_cast_to_physics_constraint_strength_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintStrengthTimeline *derived = static_cast<PhysicsConstraintStrengthTimeline *>(base);
	return (spine_physics_constraint_strength_timeline) derived;
}

spine_physics_constraint_timeline spine_constraint_timeline_cast_to_physics_constraint_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintTimeline *derived = static_cast<PhysicsConstraintTimeline *>(base);
	return (spine_physics_constraint_timeline) derived;
}

spine_physics_constraint_wind_timeline spine_constraint_timeline_cast_to_physics_constraint_wind_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	PhysicsConstraintWindTimeline *derived = static_cast<PhysicsConstraintWindTimeline *>(base);
	return (spine_physics_constraint_wind_timeline) derived;
}

spine_range_constraint_mix_timeline spine_constraint_timeline_cast_to_range_constraint_mix_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	RangeConstraintMixTimeline *derived = static_cast<RangeConstraintMixTimeline *>(base);
	return (spine_range_constraint_mix_timeline) derived;
}

spine_range_constraint_timeline spine_constraint_timeline_cast_to_range_constraint_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	RangeConstraintTimeline *derived = static_cast<RangeConstraintTimeline *>(base);
	return (spine_range_constraint_timeline) derived;
}

spine_slider_mix_timeline spine_constraint_timeline_cast_to_slider_mix_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	SliderMixTimeline *derived = static_cast<SliderMixTimeline *>(base);
	return (spine_slider_mix_timeline) derived;
}

spine_slider_timeline spine_constraint_timeline_cast_to_slider_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	SliderTimeline *derived = static_cast<SliderTimeline *>(base);
	return (spine_slider_timeline) derived;
}

spine_transform_constraint_timeline spine_constraint_timeline_cast_to_transform_constraint_timeline(spine_constraint_timeline obj) {
	ConstraintTimeline *base = (ConstraintTimeline *) obj;
	TransformConstraintTimeline *derived = static_cast<TransformConstraintTimeline *>(base);
	return (spine_transform_constraint_timeline) derived;
}

spine_deform_timeline spine_percent_timeline_cast_to_deform_timeline(spine_percent_timeline obj) {
	PercentTimeline *base = (PercentTimeline *) obj;
	DeformTimeline *derived = static_cast<DeformTimeline *>(base);
	return (spine_deform_timeline) derived;
}

spine_style_array_timeline spine_percent_timeline_cast_to_style_array_timeline(spine_percent_timeline obj) {
	PercentTimeline *base = (PercentTimeline *) obj;
	StyleArrayTimeline *derived = static_cast<StyleArrayTimeline *>(base);
	return (spine_style_array_timeline) derived;
}

spine_fill spine_style_cast_to_fill(spine_style obj) {
	Style *base = (Style *) obj;
	Fill *derived = static_cast<Fill *>(base);
	return (spine_fill) derived;
}

spine_stroke spine_style_cast_to_stroke(spine_style obj) {
	Style *base = (Style *) obj;
	Stroke *derived = static_cast<Stroke *>(base);
	return (spine_stroke) derived;
}

spine_from_direction spine_from_property_cast_to_from_direction(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromDirection *derived = static_cast<FromDirection *>(base);
	return (spine_from_direction) derived;
}

spine_from_distance spine_from_property_cast_to_from_distance(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromDistance *derived = static_cast<FromDistance *>(base);
	return (spine_from_distance) derived;
}

spine_from_rotate spine_from_property_cast_to_from_rotate(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromRotate *derived = static_cast<FromRotate *>(base);
	return (spine_from_rotate) derived;
}

spine_from_scale_x spine_from_property_cast_to_from_scale_x(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromScaleX *derived = static_cast<FromScaleX *>(base);
	return (spine_from_scale_x) derived;
}

spine_from_scale_y spine_from_property_cast_to_from_scale_y(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromScaleY *derived = static_cast<FromScaleY *>(base);
	return (spine_from_scale_y) derived;
}

spine_from_shear_y spine_from_property_cast_to_from_shear_y(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromShearY *derived = static_cast<FromShearY *>(base);
	return (spine_from_shear_y) derived;
}

spine_from_x spine_from_property_cast_to_from_x(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromX *derived = static_cast<FromX *>(base);
	return (spine_from_x) derived;
}

spine_from_y spine_from_property_cast_to_from_y(spine_from_property obj) {
	FromProperty *base = (FromProperty *) obj;
	FromY *derived = static_cast<FromY *>(base);
	return (spine_from_y) derived;
}

spine_group_alpha_timeline spine_alpha_timeline_cast_to_group_alpha_timeline(spine_alpha_timeline obj) {
	AlphaTimeline *base = (AlphaTimeline *) obj;
	GroupAlphaTimeline *derived = static_cast<GroupAlphaTimeline *>(base);
	return (spine_group_alpha_timeline) derived;
}

spine_slot_alpha_timeline spine_alpha_timeline_cast_to_slot_alpha_timeline(spine_alpha_timeline obj) {
	AlphaTimeline *base = (AlphaTimeline *) obj;
	SlotAlphaTimeline *derived = static_cast<SlotAlphaTimeline *>(base);
	return (spine_slot_alpha_timeline) derived;
}

spine_group_alpha_timeline spine_group_timeline_cast_to_group_alpha_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupAlphaTimeline *derived = static_cast<GroupAlphaTimeline *>(base);
	return (spine_group_alpha_timeline) derived;
}

spine_group_blend_timeline spine_group_timeline_cast_to_group_blend_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupBlendTimeline *derived = static_cast<GroupBlendTimeline *>(base);
	return (spine_group_blend_timeline) derived;
}

spine_group_clip_timeline spine_group_timeline_cast_to_group_clip_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupClipTimeline *derived = static_cast<GroupClipTimeline *>(base);
	return (spine_group_clip_timeline) derived;
}

spine_group_rgb2_timeline spine_group_timeline_cast_to_group_rgb2_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupRGB2Timeline *derived = static_cast<GroupRGB2Timeline *>(base);
	return (spine_group_rgb2_timeline) derived;
}

spine_group_rgba2_timeline spine_group_timeline_cast_to_group_rgba2_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupRGBA2Timeline *derived = static_cast<GroupRGBA2Timeline *>(base);
	return (spine_group_rgba2_timeline) derived;
}

spine_group_rgba_timeline spine_group_timeline_cast_to_group_rgba_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupRGBATimeline *derived = static_cast<GroupRGBATimeline *>(base);
	return (spine_group_rgba_timeline) derived;
}

spine_group_rgb_timeline spine_group_timeline_cast_to_group_rgb_timeline(spine_group_timeline obj) {
	GroupTimeline *base = (GroupTimeline *) obj;
	GroupRGBTimeline *derived = static_cast<GroupRGBTimeline *>(base);
	return (spine_group_rgb_timeline) derived;
}

spine_group_blend_timeline spine_blend_timeline_cast_to_group_blend_timeline(spine_blend_timeline obj) {
	BlendTimeline *base = (BlendTimeline *) obj;
	GroupBlendTimeline *derived = static_cast<GroupBlendTimeline *>(base);
	return (spine_group_blend_timeline) derived;
}

spine_slot_blend_timeline spine_blend_timeline_cast_to_slot_blend_timeline(spine_blend_timeline obj) {
	BlendTimeline *base = (BlendTimeline *) obj;
	SlotBlendTimeline *derived = static_cast<SlotBlendTimeline *>(base);
	return (spine_slot_blend_timeline) derived;
}

spine_group_pose spine_blend_pose_cast_to_group_pose(spine_blend_pose obj) {
	BlendPose *base = (BlendPose *) obj;
	GroupPose *derived = static_cast<GroupPose *>(base);
	return (spine_group_pose) derived;
}

spine_slot_pose spine_blend_pose_cast_to_slot_pose(spine_blend_pose obj) {
	BlendPose *base = (BlendPose *) obj;
	SlotPose *derived = static_cast<SlotPose *>(base);
	return (spine_slot_pose) derived;
}

spine_group_rgb2_timeline spine_rgb2_timeline_cast_to_group_rgb2_timeline(spine_rgb2_timeline obj) {
	RGB2Timeline *base = (RGB2Timeline *) obj;
	GroupRGB2Timeline *derived = static_cast<GroupRGB2Timeline *>(base);
	return (spine_group_rgb2_timeline) derived;
}

spine_slot_rgb2_timeline spine_rgb2_timeline_cast_to_slot_rgb2_timeline(spine_rgb2_timeline obj) {
	RGB2Timeline *base = (RGB2Timeline *) obj;
	SlotRGB2Timeline *derived = static_cast<SlotRGB2Timeline *>(base);
	return (spine_slot_rgb2_timeline) derived;
}

spine_group_rgba2_timeline spine_rgba2_timeline_cast_to_group_rgba2_timeline(spine_rgba2_timeline obj) {
	RGBA2Timeline *base = (RGBA2Timeline *) obj;
	GroupRGBA2Timeline *derived = static_cast<GroupRGBA2Timeline *>(base);
	return (spine_group_rgba2_timeline) derived;
}

spine_slot_rgba2_timeline spine_rgba2_timeline_cast_to_slot_rgba2_timeline(spine_rgba2_timeline obj) {
	RGBA2Timeline *base = (RGBA2Timeline *) obj;
	SlotRGBA2Timeline *derived = static_cast<SlotRGBA2Timeline *>(base);
	return (spine_slot_rgba2_timeline) derived;
}

spine_group_rgba_timeline spine_rgba_timeline_cast_to_group_rgba_timeline(spine_rgba_timeline obj) {
	RGBATimeline *base = (RGBATimeline *) obj;
	GroupRGBATimeline *derived = static_cast<GroupRGBATimeline *>(base);
	return (spine_group_rgba_timeline) derived;
}

spine_slot_rgba_timeline spine_rgba_timeline_cast_to_slot_rgba_timeline(spine_rgba_timeline obj) {
	RGBATimeline *base = (RGBATimeline *) obj;
	SlotRGBATimeline *derived = static_cast<SlotRGBATimeline *>(base);
	return (spine_slot_rgba_timeline) derived;
}

spine_group_rgb_timeline spine_rgb_timeline_cast_to_group_rgb_timeline(spine_rgb_timeline obj) {
	RGBTimeline *base = (RGBTimeline *) obj;
	GroupRGBTimeline *derived = static_cast<GroupRGBTimeline *>(base);
	return (spine_group_rgb_timeline) derived;
}

spine_slot_rgb_timeline spine_rgb_timeline_cast_to_slot_rgb_timeline(spine_rgb_timeline obj) {
	RGBTimeline *base = (RGBTimeline *) obj;
	SlotRGBTimeline *derived = static_cast<SlotRGBTimeline *>(base);
	return (spine_slot_rgb_timeline) derived;
}

spine_ik_constraint spine_ik_constraint_base_cast_to_ik_constraint(spine_ik_constraint_base obj) {
	IkConstraintBase *base = (IkConstraintBase *) obj;
	IkConstraint *derived = static_cast<IkConstraint *>(base);
	return (spine_ik_constraint) derived;
}

spine_ik_constraint spine_constraint_cast_to_ik_constraint(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	IkConstraint *derived = static_cast<IkConstraint *>(base);
	return (spine_ik_constraint) derived;
}

spine_ik_constraint_base spine_constraint_cast_to_ik_constraint_base(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	IkConstraintBase *derived = static_cast<IkConstraintBase *>(base);
	return (spine_ik_constraint_base) derived;
}

spine_path_constraint spine_constraint_cast_to_path_constraint(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	PathConstraint *derived = static_cast<PathConstraint *>(base);
	return (spine_path_constraint) derived;
}

spine_path_constraint_base spine_constraint_cast_to_path_constraint_base(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	PathConstraintBase *derived = static_cast<PathConstraintBase *>(base);
	return (spine_path_constraint_base) derived;
}

spine_physics_constraint spine_constraint_cast_to_physics_constraint(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	PhysicsConstraint *derived = static_cast<PhysicsConstraint *>(base);
	return (spine_physics_constraint) derived;
}

spine_physics_constraint_base spine_constraint_cast_to_physics_constraint_base(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	PhysicsConstraintBase *derived = static_cast<PhysicsConstraintBase *>(base);
	return (spine_physics_constraint_base) derived;
}

spine_range_constraint spine_constraint_cast_to_range_constraint(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	RangeConstraint *derived = static_cast<RangeConstraint *>(base);
	return (spine_range_constraint) derived;
}

spine_range_constraint_base spine_constraint_cast_to_range_constraint_base(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	RangeConstraintBase *derived = static_cast<RangeConstraintBase *>(base);
	return (spine_range_constraint_base) derived;
}

spine_slider spine_constraint_cast_to_slider(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	Slider *derived = static_cast<Slider *>(base);
	return (spine_slider) derived;
}

spine_slider_base spine_constraint_cast_to_slider_base(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	SliderBase *derived = static_cast<SliderBase *>(base);
	return (spine_slider_base) derived;
}

spine_transform_constraint spine_constraint_cast_to_transform_constraint(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	TransformConstraint *derived = static_cast<TransformConstraint *>(base);
	return (spine_transform_constraint) derived;
}

spine_transform_constraint_base spine_constraint_cast_to_transform_constraint_base(spine_constraint obj) {
	Constraint *base = (Constraint *) obj;
	TransformConstraintBase *derived = static_cast<TransformConstraintBase *>(base);
	return (spine_transform_constraint_base) derived;
}

spine_ik_constraint_data spine_constraint_data_cast_to_ik_constraint_data(spine_constraint_data obj) {
	ConstraintData *base = (ConstraintData *) obj;
	IkConstraintData *derived = static_cast<IkConstraintData *>(base);
	return (spine_ik_constraint_data) derived;
}

spine_path_constraint_data spine_constraint_data_cast_to_path_constraint_data(spine_constraint_data obj) {
	ConstraintData *base = (ConstraintData *) obj;
	PathConstraintData *derived = static_cast<PathConstraintData *>(base);
	return (spine_path_constraint_data) derived;
}

spine_physics_constraint_data spine_constraint_data_cast_to_physics_constraint_data(spine_constraint_data obj) {
	ConstraintData *base = (ConstraintData *) obj;
	PhysicsConstraintData *derived = static_cast<PhysicsConstraintData *>(base);
	return (spine_physics_constraint_data) derived;
}

spine_range_constraint_data spine_constraint_data_cast_to_range_constraint_data(spine_constraint_data obj) {
	ConstraintData *base = (ConstraintData *) obj;
	RangeConstraintData *derived = static_cast<RangeConstraintData *>(base);
	return (spine_range_constraint_data) derived;
}

spine_slider_data spine_constraint_data_cast_to_slider_data(spine_constraint_data obj) {
	ConstraintData *base = (ConstraintData *) obj;
	SliderData *derived = static_cast<SliderData *>(base);
	return (spine_slider_data) derived;
}

spine_transform_constraint_data spine_constraint_data_cast_to_transform_constraint_data(spine_constraint_data obj) {
	ConstraintData *base = (ConstraintData *) obj;
	TransformConstraintData *derived = static_cast<TransformConstraintData *>(base);
	return (spine_transform_constraint_data) derived;
}

spine_path_constraint spine_path_constraint_base_cast_to_path_constraint(spine_path_constraint_base obj) {
	PathConstraintBase *base = (PathConstraintBase *) obj;
	PathConstraint *derived = static_cast<PathConstraint *>(base);
	return (spine_path_constraint) derived;
}

spine_path_constraint_position_timeline spine_constraint_timeline1_cast_to_path_constraint_position_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PathConstraintPositionTimeline *derived = static_cast<PathConstraintPositionTimeline *>(base);
	return (spine_path_constraint_position_timeline) derived;
}

spine_path_constraint_spacing_timeline spine_constraint_timeline1_cast_to_path_constraint_spacing_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PathConstraintSpacingTimeline *derived = static_cast<PathConstraintSpacingTimeline *>(base);
	return (spine_path_constraint_spacing_timeline) derived;
}

spine_physics_constraint_damping_timeline spine_constraint_timeline1_cast_to_physics_constraint_damping_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintDampingTimeline *derived = static_cast<PhysicsConstraintDampingTimeline *>(base);
	return (spine_physics_constraint_damping_timeline) derived;
}

spine_physics_constraint_gravity_timeline spine_constraint_timeline1_cast_to_physics_constraint_gravity_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintGravityTimeline *derived = static_cast<PhysicsConstraintGravityTimeline *>(base);
	return (spine_physics_constraint_gravity_timeline) derived;
}

spine_physics_constraint_inertia_timeline spine_constraint_timeline1_cast_to_physics_constraint_inertia_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintInertiaTimeline *derived = static_cast<PhysicsConstraintInertiaTimeline *>(base);
	return (spine_physics_constraint_inertia_timeline) derived;
}

spine_physics_constraint_mass_timeline spine_constraint_timeline1_cast_to_physics_constraint_mass_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintMassTimeline *derived = static_cast<PhysicsConstraintMassTimeline *>(base);
	return (spine_physics_constraint_mass_timeline) derived;
}

spine_physics_constraint_mix_timeline spine_constraint_timeline1_cast_to_physics_constraint_mix_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintMixTimeline *derived = static_cast<PhysicsConstraintMixTimeline *>(base);
	return (spine_physics_constraint_mix_timeline) derived;
}

spine_physics_constraint_strength_timeline spine_constraint_timeline1_cast_to_physics_constraint_strength_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintStrengthTimeline *derived = static_cast<PhysicsConstraintStrengthTimeline *>(base);
	return (spine_physics_constraint_strength_timeline) derived;
}

spine_physics_constraint_timeline spine_constraint_timeline1_cast_to_physics_constraint_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintTimeline *derived = static_cast<PhysicsConstraintTimeline *>(base);
	return (spine_physics_constraint_timeline) derived;
}

spine_physics_constraint_wind_timeline spine_constraint_timeline1_cast_to_physics_constraint_wind_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	PhysicsConstraintWindTimeline *derived = static_cast<PhysicsConstraintWindTimeline *>(base);
	return (spine_physics_constraint_wind_timeline) derived;
}

spine_range_constraint_mix_timeline spine_constraint_timeline1_cast_to_range_constraint_mix_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	RangeConstraintMixTimeline *derived = static_cast<RangeConstraintMixTimeline *>(base);
	return (spine_range_constraint_mix_timeline) derived;
}

spine_slider_mix_timeline spine_constraint_timeline1_cast_to_slider_mix_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	SliderMixTimeline *derived = static_cast<SliderMixTimeline *>(base);
	return (spine_slider_mix_timeline) derived;
}

spine_slider_timeline spine_constraint_timeline1_cast_to_slider_timeline(spine_constraint_timeline1 obj) {
	ConstraintTimeline1 *base = (ConstraintTimeline1 *) obj;
	SliderTimeline *derived = static_cast<SliderTimeline *>(base);
	return (spine_slider_timeline) derived;
}

spine_physics_constraint spine_physics_constraint_base_cast_to_physics_constraint(spine_physics_constraint_base obj) {
	PhysicsConstraintBase *base = (PhysicsConstraintBase *) obj;
	PhysicsConstraint *derived = static_cast<PhysicsConstraint *>(base);
	return (spine_physics_constraint) derived;
}

spine_physics_constraint_damping_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_damping_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintDampingTimeline *derived = static_cast<PhysicsConstraintDampingTimeline *>(base);
	return (spine_physics_constraint_damping_timeline) derived;
}

spine_physics_constraint_gravity_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_gravity_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintGravityTimeline *derived = static_cast<PhysicsConstraintGravityTimeline *>(base);
	return (spine_physics_constraint_gravity_timeline) derived;
}

spine_physics_constraint_inertia_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_inertia_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintInertiaTimeline *derived = static_cast<PhysicsConstraintInertiaTimeline *>(base);
	return (spine_physics_constraint_inertia_timeline) derived;
}

spine_physics_constraint_mass_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_mass_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintMassTimeline *derived = static_cast<PhysicsConstraintMassTimeline *>(base);
	return (spine_physics_constraint_mass_timeline) derived;
}

spine_physics_constraint_mix_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_mix_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintMixTimeline *derived = static_cast<PhysicsConstraintMixTimeline *>(base);
	return (spine_physics_constraint_mix_timeline) derived;
}

spine_physics_constraint_strength_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_strength_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintStrengthTimeline *derived = static_cast<PhysicsConstraintStrengthTimeline *>(base);
	return (spine_physics_constraint_strength_timeline) derived;
}

spine_physics_constraint_wind_timeline spine_physics_constraint_timeline_cast_to_physics_constraint_wind_timeline(
	spine_physics_constraint_timeline obj) {
	PhysicsConstraintTimeline *base = (PhysicsConstraintTimeline *) obj;
	PhysicsConstraintWindTimeline *derived = static_cast<PhysicsConstraintWindTimeline *>(base);
	return (spine_physics_constraint_wind_timeline) derived;
}

spine_range_constraint spine_range_constraint_base_cast_to_range_constraint(spine_range_constraint_base obj) {
	RangeConstraintBase *base = (RangeConstraintBase *) obj;
	RangeConstraint *derived = static_cast<RangeConstraint *>(base);
	return (spine_range_constraint) derived;
}

spine_rotate_timeline spine_bone_timeline1_cast_to_rotate_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	RotateTimeline *derived = static_cast<RotateTimeline *>(base);
	return (spine_rotate_timeline) derived;
}

spine_scale_x_timeline spine_bone_timeline1_cast_to_scale_x_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	ScaleXTimeline *derived = static_cast<ScaleXTimeline *>(base);
	return (spine_scale_x_timeline) derived;
}

spine_scale_y_timeline spine_bone_timeline1_cast_to_scale_y_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	ScaleYTimeline *derived = static_cast<ScaleYTimeline *>(base);
	return (spine_scale_y_timeline) derived;
}

spine_shear_x_timeline spine_bone_timeline1_cast_to_shear_x_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	ShearXTimeline *derived = static_cast<ShearXTimeline *>(base);
	return (spine_shear_x_timeline) derived;
}

spine_shear_y_timeline spine_bone_timeline1_cast_to_shear_y_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	ShearYTimeline *derived = static_cast<ShearYTimeline *>(base);
	return (spine_shear_y_timeline) derived;
}

spine_translate_x_timeline spine_bone_timeline1_cast_to_translate_x_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	TranslateXTimeline *derived = static_cast<TranslateXTimeline *>(base);
	return (spine_translate_x_timeline) derived;
}

spine_translate_y_timeline spine_bone_timeline1_cast_to_translate_y_timeline(spine_bone_timeline1 obj) {
	BoneTimeline1 *base = (BoneTimeline1 *) obj;
	TranslateYTimeline *derived = static_cast<TranslateYTimeline *>(base);
	return (spine_translate_y_timeline) derived;
}

spine_scale_timeline spine_bone_timeline2_cast_to_scale_timeline(spine_bone_timeline2 obj) {
	BoneTimeline2 *base = (BoneTimeline2 *) obj;
	ScaleTimeline *derived = static_cast<ScaleTimeline *>(base);
	return (spine_scale_timeline) derived;
}

spine_shear_timeline spine_bone_timeline2_cast_to_shear_timeline(spine_bone_timeline2 obj) {
	BoneTimeline2 *base = (BoneTimeline2 *) obj;
	ShearTimeline *derived = static_cast<ShearTimeline *>(base);
	return (spine_shear_timeline) derived;
}

spine_translate_timeline spine_bone_timeline2_cast_to_translate_timeline(spine_bone_timeline2 obj) {
	BoneTimeline2 *base = (BoneTimeline2 *) obj;
	TranslateTimeline *derived = static_cast<TranslateTimeline *>(base);
	return (spine_translate_timeline) derived;
}

spine_skeleton_binary spine_skeleton_loader_cast_to_skeleton_binary(spine_skeleton_loader obj) {
	SkeletonLoader *base = (SkeletonLoader *) obj;
	SkeletonBinary *derived = static_cast<SkeletonBinary *>(base);
	return (spine_skeleton_binary) derived;
}

spine_skeleton_json spine_skeleton_loader_cast_to_skeleton_json(spine_skeleton_loader obj) {
	SkeletonLoader *base = (SkeletonLoader *) obj;
	SkeletonJson *derived = static_cast<SkeletonJson *>(base);
	return (spine_skeleton_json) derived;
}

spine_slider spine_slider_base_cast_to_slider(spine_slider_base obj) {
	SliderBase *base = (SliderBase *) obj;
	Slider *derived = static_cast<Slider *>(base);
	return (spine_slider) derived;
}

spine_style_array_timeline spine_style_timeline_cast_to_style_array_timeline(spine_style_timeline obj) {
	StyleTimeline *base = (StyleTimeline *) obj;
	StyleArrayTimeline *derived = static_cast<StyleArrayTimeline *>(base);
	return (spine_style_array_timeline) derived;
}

spine_style_bool_timeline spine_style_timeline_cast_to_style_bool_timeline(spine_style_timeline obj) {
	StyleTimeline *base = (StyleTimeline *) obj;
	StyleBoolTimeline *derived = static_cast<StyleBoolTimeline *>(base);
	return (spine_style_bool_timeline) derived;
}

spine_style_color_timeline spine_style_timeline_cast_to_style_color_timeline(spine_style_timeline obj) {
	StyleTimeline *base = (StyleTimeline *) obj;
	StyleColorTimeline *derived = static_cast<StyleColorTimeline *>(base);
	return (spine_style_color_timeline) derived;
}

spine_style_sequence_timeline spine_style_timeline_cast_to_style_sequence_timeline(spine_style_timeline obj) {
	StyleTimeline *base = (StyleTimeline *) obj;
	StyleSequenceTimeline *derived = static_cast<StyleSequenceTimeline *>(base);
	return (spine_style_sequence_timeline) derived;
}

spine_style_timeline1 spine_style_timeline_cast_to_style_timeline1(spine_style_timeline obj) {
	StyleTimeline *base = (StyleTimeline *) obj;
	StyleTimeline1 *derived = static_cast<StyleTimeline1 *>(base);
	return (spine_style_timeline1) derived;
}

spine_to_direction spine_to_property_cast_to_to_direction(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToDirection *derived = static_cast<ToDirection *>(base);
	return (spine_to_direction) derived;
}

spine_to_distance spine_to_property_cast_to_to_distance(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToDistance *derived = static_cast<ToDistance *>(base);
	return (spine_to_distance) derived;
}

spine_to_rotate spine_to_property_cast_to_to_rotate(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToRotate *derived = static_cast<ToRotate *>(base);
	return (spine_to_rotate) derived;
}

spine_to_scale_x spine_to_property_cast_to_to_scale_x(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToScaleX *derived = static_cast<ToScaleX *>(base);
	return (spine_to_scale_x) derived;
}

spine_to_scale_y spine_to_property_cast_to_to_scale_y(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToScaleY *derived = static_cast<ToScaleY *>(base);
	return (spine_to_scale_y) derived;
}

spine_to_shear_y spine_to_property_cast_to_to_shear_y(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToShearY *derived = static_cast<ToShearY *>(base);
	return (spine_to_shear_y) derived;
}

spine_to_x spine_to_property_cast_to_to_x(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToX *derived = static_cast<ToX *>(base);
	return (spine_to_x) derived;
}

spine_to_y spine_to_property_cast_to_to_y(spine_to_property obj) {
	ToProperty *base = (ToProperty *) obj;
	ToY *derived = static_cast<ToY *>(base);
	return (spine_to_y) derived;
}

spine_transform_constraint spine_transform_constraint_base_cast_to_transform_constraint(spine_transform_constraint_base obj) {
	TransformConstraintBase *base = (TransformConstraintBase *) obj;
	TransformConstraint *derived = static_cast<TransformConstraint *>(base);
	return (spine_transform_constraint) derived;
}
