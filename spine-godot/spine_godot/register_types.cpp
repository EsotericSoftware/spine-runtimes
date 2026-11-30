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

#include "SpineCommon.h"
#ifndef SPINE_GODOT_EXTENSION
#include "modules/register_module_types.h"
#endif
#include "register_types.h"
#include "SpineEditorPlugin.h"
#include "SpineAtlasResource.h"
#include "SpineSkeletonFileResource.h"
#include "SpineSkeletonDataResource.h"
#include "SpineSprite.h"
#if VERSION_MAJOR > 3
#include "SpineSprite3D.h"
#include "SpineSlotNode3D.h"
#endif
#include "SpineController.h"
#include "SpineSkeleton.h"
#include "SpineAnimationState.h"
#include "SpineAnimationTrack.h"
#include "SpineEventData.h"
#include "SpineEvent.h"
#include "SpineTrackEntry.h"
#include "SpineBoneData.h"
#include "SpineBoneLocal.h"
#include "SpineBonePose.h"
#include "SpineSlotData.h"
#include "SpineSlotPose.h"
#include "SpineAttachment.h"
#include "SpineConstraintData.h"
#include "SpineSkin.h"
#include "SpineIkConstraintData.h"
#include "SpineIkConstraint.h"
#include "SpineIkConstraintPose.h"
#include "SpineTransformConstraintData.h"
#include "SpineTransformConstraint.h"
#include "SpineTransformConstraintPose.h"
#include "SpinePathConstraintData.h"
#include "SpinePathConstraint.h"
#include "SpinePathConstraintPose.h"
#include "SpinePhysicsConstraintData.h"
#include "SpinePhysicsConstraint.h"
#include "SpinePhysicsConstraintPose.h"
#include "SpineSlider.h"
#include "SpineSliderData.h"
#include "SpineSliderPose.h"
#include "SpineTimeline.h"
#include "SpineConstant.h"
#include "SpineSlotNode.h"
#include "SpineBoneNode.h"
#include "spine/Bone.h"

static SpineAtlasResourceFormatLoader *atlas_loader;
static SpineAtlasResourceFormatSaver *atlas_saver;
static SpineSkeletonFileResourceFormatLoader *skeleton_file_loader;
static SpineSkeletonFileResourceFormatSaver *skeleton_file_saver;

#ifdef TOOLS_ENABLED
#ifdef SPINE_GODOT_EXTENSION
#include <godot_cpp/classes/editor_plugin_registration.hpp>
#else
#include "editor/editor_node.h"
#include "SpineEditorPlugin.h"

static void editor_init_callback() {
	EditorNode::get_singleton()->add_editor_plugin(memnew(SpineEditorPlugin(EditorNode::get_singleton())));
}
#endif
#endif

#ifdef SPINE_GODOT_EXTENSION
void initialize_spine_godot_module(ModuleInitializationLevel level) {
	if (level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
#ifdef TOOLS_ENABLED
		GDREGISTER_CLASS(SpineAtlasResourceImportPlugin);
		GDREGISTER_CLASS(SpineJsonResourceImportPlugin);
		GDREGISTER_CLASS(SpineBinaryResourceImportPlugin);
		GDREGISTER_CLASS(SpineSkeletonDataResourceInspectorPlugin);
		GDREGISTER_CLASS(SpineEditorPropertyAnimationMixes);
		GDREGISTER_INTERNAL_CLASS(SpineSprite3DGizmoPlugin);
		GDREGISTER_CLASS(SpineEditorPlugin);
		EditorPlugins::add_plugin_class(StringName("SpineEditorPlugin"));
#endif
		return;
	}
	if (level == MODULE_INITIALIZATION_LEVEL_CORE) {
		GDREGISTER_CLASS(SpineAtlasResourceFormatLoader);
		GDREGISTER_CLASS(SpineAtlasResourceFormatSaver);
		GDREGISTER_CLASS(SpineSkeletonFileResourceFormatLoader);
		GDREGISTER_CLASS(SpineSkeletonFileResourceFormatSaver);
		return;
	}
	if (level != MODULE_INITIALIZATION_LEVEL_SCENE) return;
#else
#if VERSION_MAJOR > 3
void initialize_spine_godot_module(ModuleInitializationLevel level) {
	if (level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
#ifdef TOOLS_ENABLED
		EditorNode::add_init_callback(editor_init_callback);
		GDREGISTER_INTERNAL_CLASS(SpineSprite3DGizmoPlugin);
		GDREGISTER_CLASS(SpineEditorPropertyAnimationMixes);
		return;
#endif
	}
	if (level != MODULE_INITIALIZATION_LEVEL_CORE) return;
#else
void register_spine_godot_types() {
#ifdef TOOLS_ENABLED
	EditorNode::add_init_callback(editor_init_callback);
	GDREGISTER_CLASS(SpineEditorPropertyAnimationMixes);
#endif
#endif
#endif
	spine::Bone::setYDown(true);

#ifndef SPINE_GODOT_EXTENSION
	GDREGISTER_CLASS(SpineAtlasResourceFormatLoader);
	GDREGISTER_CLASS(SpineAtlasResourceFormatSaver);
	GDREGISTER_CLASS(SpineSkeletonFileResourceFormatLoader);
	GDREGISTER_CLASS(SpineSkeletonFileResourceFormatSaver);
#endif

	GDREGISTER_CLASS(SpineObjectWrapper);
	GDREGISTER_CLASS(SpineAtlasResource);
	GDREGISTER_CLASS(SpineSkeletonFileResource);
	GDREGISTER_CLASS(SpineSkeletonDataResource);
	GDREGISTER_CLASS(SpineAnimationMix);
	GDREGISTER_INTERNAL_CLASS(SpineController);
	GDREGISTER_CLASS(SpineSprite);
	GDREGISTER_CLASS(SpineMesh2D);
#if VERSION_MAJOR > 3
	GDREGISTER_CLASS(SpineSprite3D);
	GDREGISTER_CLASS(SpineSlotNode3D);
#endif
	GDREGISTER_CLASS(SpineSkeleton);
	GDREGISTER_CLASS(SpineAnimationState);
	GDREGISTER_CLASS(SpineAnimation);
	GDREGISTER_CLASS(SpineEventData);
	GDREGISTER_CLASS(SpineTrackEntry);
	GDREGISTER_CLASS(SpineEvent);
	GDREGISTER_CLASS(SpineBoneData);
	GDREGISTER_CLASS(SpineSlotData);
	GDREGISTER_CLASS(SpineSlotPose);
	GDREGISTER_CLASS(SpineAttachment);
	GDREGISTER_CLASS(SpineSkinEntry);
	GDREGISTER_CLASS(SpineConstraintData);
	GDREGISTER_CLASS(SpineSkin);
	GDREGISTER_CLASS(SpineIkConstraintData);
	GDREGISTER_CLASS(SpineTransformConstraintData);
	GDREGISTER_CLASS(SpinePathConstraintData);
	GDREGISTER_CLASS(SpinePhysicsConstraintData);
	GDREGISTER_CLASS(SpineBone);
	GDREGISTER_CLASS(SpineBoneLocal);
	GDREGISTER_CLASS(SpineBonePose);
	GDREGISTER_CLASS(SpineSlot);
	GDREGISTER_CLASS(SpineIkConstraint);
	GDREGISTER_CLASS(SpineIkConstraintPose);
	GDREGISTER_CLASS(SpinePathConstraint);
	GDREGISTER_CLASS(SpinePathConstraintPose);
	GDREGISTER_CLASS(SpineTransformConstraint);
	GDREGISTER_CLASS(SpineTransformConstraintPose);
	GDREGISTER_CLASS(SpinePhysicsConstraint);
	GDREGISTER_CLASS(SpinePhysicsConstraintPose);
	GDREGISTER_CLASS(SpineSlider);
	GDREGISTER_CLASS(SpineSliderData);
	GDREGISTER_CLASS(SpineSliderPose);
	GDREGISTER_CLASS(SpineTimeline);
	GDREGISTER_CLASS(SpineConstant);

	GDREGISTER_CLASS(SpineSlotNode);
	GDREGISTER_CLASS(SpineBoneNode);
	GDREGISTER_CLASS(SpineAnimationTrack);

#ifdef SPINE_GODOT_EXTENSION
#if VERSION_MAJOR > 4 || (VERSION_MAJOR == 4 && VERSION_MINOR >= 7)
	Ref<SpineAtlasResourceFormatLoader> atlas_loader_ref = memnew(SpineAtlasResourceFormatLoader);
	atlas_loader = atlas_loader_ref.ptr();
	ResourceLoader::get_singleton()->add_resource_format_loader(atlas_loader_ref);

	Ref<SpineAtlasResourceFormatSaver> atlas_saver_ref = memnew(SpineAtlasResourceFormatSaver);
	atlas_saver = atlas_saver_ref.ptr();
	ResourceSaver::get_singleton()->add_resource_format_saver(atlas_saver_ref);

	Ref<SpineSkeletonFileResourceFormatLoader> skeleton_file_loader_ref = memnew(SpineSkeletonFileResourceFormatLoader);
	skeleton_file_loader = skeleton_file_loader_ref.ptr();
	ResourceLoader::get_singleton()->add_resource_format_loader(skeleton_file_loader_ref);

	Ref<SpineSkeletonFileResourceFormatSaver> skeleton_file_saver_ref = memnew(SpineSkeletonFileResourceFormatSaver);
	skeleton_file_saver = skeleton_file_saver_ref.ptr();
	ResourceSaver::get_singleton()->add_resource_format_saver(skeleton_file_saver_ref);
#else
	atlas_loader = memnew(SpineAtlasResourceFormatLoader);
	ResourceLoader::get_singleton()->add_resource_format_loader(atlas_loader);

	atlas_saver = memnew(SpineAtlasResourceFormatSaver);
	ResourceSaver::get_singleton()->add_resource_format_saver(atlas_saver);

	skeleton_file_loader = memnew(SpineSkeletonFileResourceFormatLoader);
	ResourceLoader::get_singleton()->add_resource_format_loader(skeleton_file_loader);

	skeleton_file_saver = memnew(SpineSkeletonFileResourceFormatSaver);
	ResourceSaver::get_singleton()->add_resource_format_saver(skeleton_file_saver);
#endif
#else
#if VERSION_MAJOR > 3
#if VERSION_MAJOR > 4 || (VERSION_MAJOR == 4 && VERSION_MINOR >= 7)
	Ref<SpineAtlasResourceFormatLoader> atlas_loader_ref = memnew(SpineAtlasResourceFormatLoader);
	atlas_loader = atlas_loader_ref.ptr();
	ResourceLoader::add_resource_format_loader(atlas_loader_ref);

	Ref<SpineAtlasResourceFormatSaver> atlas_saver_ref = memnew(SpineAtlasResourceFormatSaver);
	atlas_saver = atlas_saver_ref.ptr();
	ResourceSaver::add_resource_format_saver(atlas_saver_ref);

	Ref<SpineSkeletonFileResourceFormatLoader> skeleton_file_loader_ref = memnew(SpineSkeletonFileResourceFormatLoader);
	skeleton_file_loader = skeleton_file_loader_ref.ptr();
	ResourceLoader::add_resource_format_loader(skeleton_file_loader_ref);

	Ref<SpineSkeletonFileResourceFormatSaver> skeleton_file_saver_ref = memnew(SpineSkeletonFileResourceFormatSaver);
	skeleton_file_saver = skeleton_file_saver_ref.ptr();
	ResourceSaver::add_resource_format_saver(skeleton_file_saver_ref);
#else
	atlas_loader = memnew(SpineAtlasResourceFormatLoader);
	ResourceLoader::add_resource_format_loader(atlas_loader);

	atlas_saver = memnew(SpineAtlasResourceFormatSaver);
	ResourceSaver::add_resource_format_saver(atlas_saver);

	skeleton_file_loader = memnew(SpineSkeletonFileResourceFormatLoader);
	ResourceLoader::add_resource_format_loader(skeleton_file_loader);

	skeleton_file_saver = memnew(SpineSkeletonFileResourceFormatSaver);
	ResourceSaver::add_resource_format_saver(skeleton_file_saver);
#endif
#else
	atlas_loader = memnew(SpineAtlasResourceFormatLoader);
	ResourceLoader::add_resource_format_loader(atlas_loader);

	atlas_saver = memnew(SpineAtlasResourceFormatSaver);
	ResourceSaver::add_resource_format_saver(atlas_saver);

	skeleton_file_loader = memnew(SpineSkeletonFileResourceFormatLoader);
	ResourceLoader::add_resource_format_loader(skeleton_file_loader);

	skeleton_file_saver = memnew(SpineSkeletonFileResourceFormatSaver);
	ResourceSaver::add_resource_format_saver(skeleton_file_saver);
#endif
#endif
}

#ifdef SPINE_GODOT_EXTENSION
void uninitialize_spine_godot_module(ModuleInitializationLevel level) {
	if (level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		SpineSprite3D::clear_statics();
		SpineSprite::clear_statics();
		return;
	}
	if (level != MODULE_INITIALIZATION_LEVEL_CORE) return;

	ResourceLoader::get_singleton()->remove_resource_format_loader(atlas_loader);
	ResourceSaver::get_singleton()->remove_resource_format_saver(atlas_saver);
	ResourceLoader::get_singleton()->remove_resource_format_loader(skeleton_file_loader);
	ResourceSaver::get_singleton()->remove_resource_format_saver(skeleton_file_saver);
	atlas_loader = nullptr;
	atlas_saver = nullptr;
	skeleton_file_loader = nullptr;
	skeleton_file_saver = nullptr;
}
#elif VERSION_MAJOR > 3
void uninitialize_spine_godot_module(ModuleInitializationLevel level) {
	if (level == MODULE_INITIALIZATION_LEVEL_SCENE) {
		SpineSprite3D::clear_statics();
		SpineSprite::clear_statics();
		return;
	}
	if (level != MODULE_INITIALIZATION_LEVEL_CORE) return;
	ResourceLoader::remove_resource_format_loader(atlas_loader);
	ResourceSaver::remove_resource_format_saver(atlas_saver);
	ResourceLoader::remove_resource_format_loader(skeleton_file_loader);
	ResourceSaver::remove_resource_format_saver(skeleton_file_saver);
	atlas_loader = nullptr;
	atlas_saver = nullptr;
	skeleton_file_loader = nullptr;
	skeleton_file_saver = nullptr;
}
#else
void unregister_spine_godot_types() {
	ResourceLoader::remove_resource_format_loader(atlas_loader);
	ResourceSaver::remove_resource_format_saver(atlas_saver);
	ResourceLoader::remove_resource_format_loader(skeleton_file_loader);
	ResourceSaver::remove_resource_format_saver(skeleton_file_saver);
	atlas_loader = nullptr;
	atlas_saver = nullptr;
	skeleton_file_loader = nullptr;
	skeleton_file_saver = nullptr;
}
#endif


#ifdef SPINE_GODOT_EXTENSION
extern "C" GDExtensionBool GDE_EXPORT spine_godot_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address,
															   GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer(initialize_spine_godot_module);
	init_obj.register_terminator(uninitialize_spine_godot_module);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_CORE);
	return init_obj.init();
}
#endif
