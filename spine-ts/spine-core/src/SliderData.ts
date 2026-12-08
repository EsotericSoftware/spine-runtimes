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

import type { Animation } from "./Animation.js";
import type { BoneData } from "./BoneData.js";
import { ConstraintData } from "./ConstraintData.js";
import type { Skeleton } from "./Skeleton.js";
import { Slider } from "./Slider.js";
import { SliderPose } from "./SliderPose.js";
import type { FromProperty } from "./TransformConstraintData.js";
import type { MathUtils } from "./Utils.js";
import type { VertexSource } from "./VertexSource.js";

/** Stores the setup pose for a {@link Slider}. */
export class SliderData extends ConstraintData<Slider, SliderPose> {
	/** The animation the slider will apply. */
	animation!: Animation;

	/** When true, the animation is applied by adding it to the current pose rather than overwriting it. */
	additive = false;

	/** When true, the animation repeats after its duration, otherwise the last frame is used. */
	loop = false;

	/** When set, the bone's transform property is used to set the slider's {@link SliderPose.time}. */
	bone: BoneData | null = null;

	/** When set, the world transform read from the vertices is used to set the slider's {@link SliderPose.time}, like a
	 * {@link bone}. */
	vertexSource: VertexSource | null = null;

	/** When a bone is set, the bone is read relative to this bone. Otherwise distance and direction are relative to the bone's
	 * parent, or the {@link VertexSource.slot | slot} bone of a vertex source. */
	relative: BoneData | null = null;

	/** When a bone is set, the specified transform property is used to set the slider's {@link SliderPose.time}. */
	property: FromProperty | null = null;

	/** When a bone is set, the offset is added to the property. */
	offset = 0;

	/** When a bone is set, this is the scale of the {@link property} value in relation to the slider time. */
	scale = 0;

	/** When a bone is set, the slider time for the maximum bone property value. Used to wrap angles. */
	max = 0;

	/** When a bone is set and not {@link loop | looping}, a percentage (0-1) of half of the time range from {@link offset} to
	 * {@link max}. When greater than 0, the time is clamped to that range and slows within this distance from either end,
	 * reaching it when the bone property is this distance past it. See {@link MathUtils.softClamp}. */
	softness = 0;

	/** When true and a bone is set, the bone's local transform property is read instead of its world transform. When
	 * {@link relative} is set, the bone is read in the relative bone's coordinate system instead of world axes. A
	 * {@link vertexSource} has no local transform, so without a relative bone it is read relative to its slot bone. */
	local = false;

	constructor (name: string) {
		super(name, new SliderPose());
	}

	public create (skeleton: Skeleton) {
		return new Slider(this, skeleton);
	}
}
