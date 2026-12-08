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

import { FloatArray } from "../Arrays.js";
import type { ClippingAttachment } from "../attachments/ClippingAttachment.js";
import type { ScissorAttachment } from "../attachments/ScissorAttachment.js";
import { Matrix4 } from "../Matrix4.js";
import { Rectangle } from "../Rectangle.js";
import type { Skeleton } from "../Skeleton.js";
import type { Slot } from "../Slot.js";
import { Color } from "../Utils.js";
import type { RenderCommands } from "./RenderCommands.js";

/** Rendering state before a separator slot or at {@link RenderCompiler.endRun}, for drawing external content interleaved with
 * the draw order: {@link RenderCommands.markers}, one per {@link RenderCommands.RUN_END} that isn't a section's last. Valid until
 * the sections emitted after the next {@link RenderCompiler.reset} reuse it. */
export class Marker {
	/** The separator slot, which starts the next run, or null at {@link RenderCompiler.endRun}. */
	slot: Slot | null = null;

	/** Skeleton the separator is in, or at endRun the skeleton recorded last, null after a shape or before any unit. */
	skeleton: Skeleton | null = null;

	/** Composed enclosing group tint of the skeleton's last draw before the separator, culled or not. White before its first draw
	 * and at endRun. Multiply external content by this color. */
	readonly tint = new Color(1, 1, 1, 1);

	/** The projection the plan compiled with, from world space to clip space (identity for {@link RenderCompiler.plan}).
	 * World positions, such as {@link polygonClipVertices}, already include the transform given to
	 * {@link RenderCompiler.record}. */
	readonly transform = new Matrix4();

	/** ID of the active polygon clip, unique among the drawn skeletons and the same in each plan, or -1. */
	polygonClipId = -1;
	polygonClipAttachment: ClippingAttachment | null = null;

	/** World space x,y pairs of the active polygon clip, empty when none. */
	readonly polygonClipVertices = new FloatArray(0);

	/** True if a {@link ScissorAttachment | scissor} is active: scissor external content to {@link scissorBounds}. */
	scissor = false;

	/** The active scissor in window space pixels, zero when none or when it clips everything. */
	readonly scissorBounds = new Rectangle();

	/** True if a required group clip was unavailable. Its content was omitted and {@link groupClipId} is -1. */
	groupClipMissing = false;

	/** ID of the resolved group clip active before the separator, unique among the drawn skeletons and the same in each plan, or
	 * -1. Culled clips (their members offscreen, external content isn't considered) resolve to the nearest produced ancestor,
	 * unavailable clips set {@link groupClipMissing}. Includes parent clip coverage but excludes clips applied later by an
	 * enclosing combined group composite. Independent of {@link polygonClipId}. */
	groupClipId = -1;

	/** The {@link RenderResources} id of the group clip page, or -1. Red channel coverage is sampled at
	 * `(x, y) * (groupClipScaleX, groupClipScaleY) + (groupClipOffsetX, groupClipOffsetY)` for window space x, y, inverse
	 * clipping is baked in. */
	groupClipResource = -1;
	groupClipScaleX = 0;
	groupClipScaleY = 0;
	groupClipOffsetX = 0;
	groupClipOffsetY = 0;

	/** Group clip coverage bounds in window space pixels, zero when none. Do not sample outside these bounds. */
	readonly groupClipBounds = new Rectangle();

	/** @internal */
	groupClipJob = -1;

	/** @internal */
	set (marker: Marker) {
		this.slot = marker.slot;
		this.skeleton = marker.skeleton;
		this.tint.setFromColor(marker.tint);
		this.transform.set(marker.transform);
		this.polygonClipId = marker.polygonClipId;
		this.polygonClipAttachment = marker.polygonClipAttachment;
		this.polygonClipVertices.clear();
		this.polygonClipVertices.addAll(marker.polygonClipVertices);
		this.scissor = marker.scissor;
		this.scissorBounds.set(marker.scissorBounds);
		this.groupClipJob = marker.groupClipJob;
		this.groupClipMissing = marker.groupClipMissing;
		this.groupClipId = marker.groupClipId;
		this.groupClipResource = marker.groupClipResource;
		this.groupClipScaleX = marker.groupClipScaleX;
		this.groupClipScaleY = marker.groupClipScaleY;
		this.groupClipOffsetX = marker.groupClipOffsetX;
		this.groupClipOffsetY = marker.groupClipOffsetY;
		this.groupClipBounds.set(marker.groupClipBounds);
	}

	/** @internal */
	clear () {
		this.slot = null;
		this.skeleton = null;
		this.polygonClipAttachment = null;
		this.polygonClipVertices.clear();
		this.scissor = false;
		this.scissorBounds.set(0, 0, 0, 0);
		this.clearGroupClip();
	}

	/** @internal */
	clearGroupClip () {
		this.groupClipJob = -1;
		this.groupClipMissing = false;
		this.groupClipId = -1;
		this.groupClipResource = -1;
		this.groupClipScaleX = 0;
		this.groupClipScaleY = 0;
		this.groupClipOffsetX = 0;
		this.groupClipOffsetY = 0;
		this.groupClipBounds.set(0, 0, 0, 0);
	}

	/** @internal */
	static pooled (markers: Marker[], index: number): Marker {
		if (index === markers.length) markers.push(new Marker());
		return markers[index];
	}
}
