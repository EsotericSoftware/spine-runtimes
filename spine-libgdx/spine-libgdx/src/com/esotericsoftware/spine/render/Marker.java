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

package com.esotericsoftware.spine.render;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.math.Rectangle;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;

/** Rendering state before a separator slot or at {@link RenderCompiler#endRun()}, for drawing external content interleaved with
 * the draw order: {@link RenderCommands#markers}, one per {@link RenderCommands#RUN_END} that isn't a section's last. Valid until
 * the sections emitted after the next {@link RenderCompiler#reset()} reuse it. */
public class Marker {
	/** The separator slot, which starts the next run, or null at {@link RenderCompiler#endRun()}. */
	public @Null Slot slot;
	/** Skeleton the separator is in, or at endRun the skeleton recorded last, null after a shape or before any unit. */
	public @Null Skeleton skeleton;
	/** Composed enclosing group tint of the skeleton's last draw before the separator, culled or not. White before its first draw
	 * and at endRun. Multiply external content by this color. */
	public final Color tint = new Color(1, 1, 1, 1);
	/** The projection the plan compiled with, from world space to clip space (identity for {@link RenderCompiler#plan(int, int)}).
	 * World positions, such as {@link #polygonClipVertices}, already include the transform given to
	 * {@link RenderCompiler#record}. */
	public final Matrix4 transform = new Matrix4();

	/** ID of the active polygon clip, unique among the drawn skeletons and the same in each plan, or -1. */
	public int polygonClipId = -1;
	public @Null ClippingAttachment polygonClipAttachment;
	/** World space x,y pairs of the active polygon clip, empty when none. */
	public final FloatArray polygonClipVertices = new FloatArray(0);

	/** True if a {@link ScissorAttachment scissor} is active: scissor external content to {@link #scissorBounds}. */
	public boolean scissor;
	/** The active scissor in window space pixels, zero when none or when it clips everything. */
	public final Rectangle scissorBounds = new Rectangle();

	/** True if a required group clip was unavailable. Its content was omitted and {@link #groupClipId} is -1. */
	public boolean groupClipMissing;
	/** ID of the resolved group clip active before the separator, unique among the drawn skeletons and the same in each plan, or
	 * -1. Culled clips (their members offscreen, external content isn't considered) resolve to the nearest produced ancestor,
	 * unavailable clips set {@link #groupClipMissing}. Includes parent clip coverage but excludes clips applied later by an
	 * enclosing combined group composite. Independent of {@link #polygonClipId}. */
	public int groupClipId = -1;
	/** The {@link RenderResources} id of the group clip page, or -1. Red channel coverage is sampled at
	 * {@code (x, y) * (groupClipScaleX, groupClipScaleY) + (groupClipOffsetX, groupClipOffsetY)} for window space x, y, inverse
	 * clipping is baked in. */
	public int groupClipResource = -1;
	public float groupClipScaleX, groupClipScaleY, groupClipOffsetX, groupClipOffsetY;
	/** Group clip coverage bounds in window space pixels, zero when none. Do not sample outside these bounds. */
	public final Rectangle groupClipBounds = new Rectangle();

	int groupClipJob = -1;

	Marker () {
	}

	void set (Marker marker) {
		slot = marker.slot;
		skeleton = marker.skeleton;
		tint.set(marker.tint);
		transform.set(marker.transform);
		polygonClipId = marker.polygonClipId;
		polygonClipAttachment = marker.polygonClipAttachment;
		polygonClipVertices.clear();
		polygonClipVertices.addAll(marker.polygonClipVertices);
		scissor = marker.scissor;
		scissorBounds.set(marker.scissorBounds);
		groupClipJob = marker.groupClipJob;
		groupClipMissing = marker.groupClipMissing;
		groupClipId = marker.groupClipId;
		groupClipResource = marker.groupClipResource;
		groupClipScaleX = marker.groupClipScaleX;
		groupClipScaleY = marker.groupClipScaleY;
		groupClipOffsetX = marker.groupClipOffsetX;
		groupClipOffsetY = marker.groupClipOffsetY;
		groupClipBounds.set(marker.groupClipBounds);
	}

	void clear () {
		slot = null;
		skeleton = null;
		polygonClipAttachment = null;
		polygonClipVertices.clear();
		scissor = false;
		scissorBounds.set(0, 0, 0, 0);
		clearGroupClip();
	}

	void clearGroupClip () {
		groupClipJob = -1;
		groupClipMissing = false;
		groupClipId = -1;
		groupClipResource = -1;
		groupClipScaleX = 0;
		groupClipScaleY = 0;
		groupClipOffsetX = 0;
		groupClipOffsetY = 0;
		groupClipBounds.set(0, 0, 0, 0);
	}

	static Marker pooled (Array<Marker> markers, int index) {
		if (index == markers.size) markers.add(new Marker());
		return markers.items[index];
	}
}
