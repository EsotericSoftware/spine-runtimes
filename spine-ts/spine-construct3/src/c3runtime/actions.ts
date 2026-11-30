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

import type { SDKInstanceClass } from "./instance";

const C3 = globalThis.C3;

C3.Plugins.EsotericSoftware_SpineConstruct3.Acts =
{
	SetSkin (this: SDKInstanceClass, skinList: string) {
		this.setSkin(skinList === "" ? [] : skinList.split(","));
	},

	Mirror (this: SDKInstanceClass, isMirrored: boolean) {
		this.mirror(isMirrored);
	},

	Flip (this: SDKInstanceClass, isFlipped: boolean) {
		this.flip(isFlipped);
	},

	SetAnimation (this: SDKInstanceClass, track: number, animation: string, loop = false, additive: 0 | 1 = 0) {
		this.setAnimation(track, animation, loop, additive === 1);
	},

	AddAnimation (this: SDKInstanceClass, track: number, animation: string, loop = false, delay = 0, additive: 0 | 1 = 0) {
		this.addAnimation(track, animation, loop, delay, additive === 1);
	},

	Play (this: SDKInstanceClass) {
		this.play();
	},

	Stop (this: SDKInstanceClass) {
		this.stop();
	},

	AddEmptyAnimation (this: SDKInstanceClass, track: number, mixDuration: number, delay: number) {
		this.addEmptyAnimation(track, mixDuration, delay);
	},

	SetEmptyAnimation (this: SDKInstanceClass, track: number, mixDuration: number) {
		this.setEmptyAnimation(track, mixDuration);
	},

	SetAttachment (this: SDKInstanceClass, slotName: string, attachmentName: string) {
		this.setAttachment(slotName, attachmentName === "" ? null : attachmentName);
	},

	CreateCustomSkin (this: SDKInstanceClass, skinName: string) {
		this.createCustomSkin(skinName);
	},

	AddCustomSkin (this: SDKInstanceClass, customSkinName: string, skinToAddName: string) {
		this.addCustomSkin(customSkinName, skinToAddName);
	},

	SetCustomSkin (this: SDKInstanceClass, skinName: string) {
		this.setCustomSkin(skinName);
	},

	SetTimeScale (this: SDKInstanceClass, track: number, timeScale: number) {
		this.setTimeScale(track, timeScale);
	},

	SetAnimationTime (this: SDKInstanceClass, track: number, time: number, units: 0 | 1) {
		this.setAnimationTime(units, time, track);
	},

	SetAnimationMix (this: SDKInstanceClass, fromName: string, toName: string, duration: number) {
		this.setAnimationMix(fromName, toName, duration);
	},

	SetDefaultMix (this: SDKInstanceClass, duration: number) {
		this.setDefaultMix(duration);
	},

	SetPhysicsMode (this: SDKInstanceClass, mode: 0 | 1 | 2 | 3) {
		this.setPhysicsMode(mode);
	},

	SetSkeletonColor (this: SDKInstanceClass, color: string) {
		this.setSkeletonColor(color);
	},

	SetTrackAlpha (this: SDKInstanceClass, alpha: number, trackIndex: number) {
		this.setTrackAlpha(alpha, trackIndex);
	},


	ClearTrack (this: SDKInstanceClass, trackIndex: number) {
		this.clearTrack(trackIndex);
	},

	SetSlotColor (this: SDKInstanceClass, slotName: string, color: string) {
		this.setSlotColor(slotName, color);
	},

	ResetSlotColors (this: SDKInstanceClass, slotName: string) {
		this.resetSlotColors(slotName);
	},

	SetBonePose (this: SDKInstanceClass, boneName: string, mode: 0 | 1, applyMode: 0 | 1, x: number | string, y: number | string, rotation: number | string, scaleX: number | string, scaleY: number | string) {
		this.setBonePose(
			boneName,
			mode === 0 ? "local" : "game",
			applyMode === 0 ? "once" : "hold",
			toNumberOrUndefined(x),
			toNumberOrUndefined(y),
			toNumberOrUndefined(rotation),
			toNumberOrUndefined(scaleX),
			toNumberOrUndefined(scaleY),
		);
	},

	ReleaseBoneHold (this: SDKInstanceClass, boneName: string, resetToSetup: boolean) {
		this.releaseBoneHold(boneName, resetToSetup);
	},

	SetupPose (this: SDKInstanceClass, target: 0 | 1 | 2) {
		this.setupPose(target);
	},

	SetupBoneSlotPose (this: SDKInstanceClass, type: 0 | 1, name: string) {
		this.setupBoneSlotPose(type === 0 ? "bone" : "slot", name);
	},

	AttachInstanceToBone (this: SDKInstanceClass, uid: number, boneName: string, offsetX: number, offsetY: number, offsetAngle: number, offsetScaleX = 1, offsetScaleY = 1) {
		this.attachInstanceToBone(uid, boneName, offsetX, offsetY, offsetAngle, offsetScaleX, offsetScaleY);
	},

	AttachObjectToBone (this: SDKInstanceClass, objectClass: IObjectType, boneName: string, offsetX: number, offsetY: number, offsetAngle: number, offsetScaleX = 1, offsetScaleY = 1) {
		const pickedInstances = objectClass.getPickedInstances();
		for (const instance of pickedInstances) {
			this.attachInstanceToBone(instance.uid, boneName, offsetX, offsetY, offsetAngle, offsetScaleX, offsetScaleY);
		}
	},

	DetachObjectFromBone (this: SDKInstanceClass, objectClass: IObjectType, boneName: string) {
		if (this.skeleton && !this.skeleton.findBone(boneName)) throw new Error(`[Spine] Bone not found: ${boneName}`);
		const pickedInstances = objectClass.getPickedInstances();
		for (const instance of pickedInstances) {
			this.detachInstanceFromBoneByUid(instance.uid, boneName);
		}
	},

	DetachAllFromBone (this: SDKInstanceClass, boneName: string) {
		if (this.skeleton && !this.skeleton.findBone(boneName)) throw new Error(`[Spine] Bone not found: ${boneName}`);
		this.detachAllFromBone(boneName);
	},

	AddHandle (this: SDKInstanceClass, type: 0 | 1, name: string, radius: number, debug: boolean) {
		this.addDragHandle(type, name, radius, debug);
	},

	RemoveHandle (this: SDKInstanceClass, type: 0 | 1, name: string) {
		this.removeDragHandle(type, name);
	},

	SetCollisionBoundingBox (this: SDKInstanceClass, slotName: string, attachmentName: string) {
		this.setCollisionBoundingBox(slotName, attachmentName);
	},

	ClearCollisionBoundingBox (this: SDKInstanceClass) {
		this.clearCollisionBoundingBox();
	},

	SetCollisionBoundingBoxDebug (this: SDKInstanceClass, enabled: boolean) {
		this.setCollisionBoundingBoxDebug(enabled);
	},

	SetCollisionBodyDrivesObject (this: SDKInstanceClass, enabled: boolean) {
		this.setCollisionBodyDrivesObject(enabled);
	},

	SetRuntimeAssetCacheRetainedWhenUnused (this: SDKInstanceClass, enabled: boolean, scope: 0 | 1) {
		this.setRuntimeAssetCacheRetainedWhenUnused(enabled, scope === 0 ? "object-type" : "all");
	},

	ReleaseCachedSpineAssets (this: SDKInstanceClass) {
		this.releaseCachedSpineAssets();
	},

	ReleaseAllCachedSpineAssets (this: SDKInstanceClass) {
		this.releaseAllCachedSpineAssets();
	},

	SetBounds (this: SDKInstanceClass, x: number, y: number, width: number, height: number) {
		this.setBounds(x, y, width, height);
	},

	SetBoundsForSkinAnimation (this: SDKInstanceClass, skins: string, animation: string) {
		this.setBoundsForSkinAnimation(skins === "" ? [] : skins.split(","), animation);
	},

	SetBoundsForSetupPose (this: SDKInstanceClass) {
		this.setBoundsForSetupPose();
	}

};

function toNumberOrUndefined (value: number | string): number | undefined {
	if (typeof value === "string" && value.trim() === "") return undefined;

	const number = typeof value === "number" ? value : Number(value);
	if (!Number.isFinite(number)) throw new Error(`[Spine] Bone pose value must be a finite number or empty: ${value}`);
	return number;
}