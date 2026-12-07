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

package com.esotericsoftware.spine;

/** The base class for poses with a blend mode: {@link SlotPose} and {@link GroupPose}. */
abstract public class BlendPose {
	BlendMode blendMode = BlendMode.normal, blendFallback = BlendMode.normal;
	boolean blendSpill;
	float blendAmount = 1;

	void setBlend (BlendPose pose) {
		blendMode = pose.blendMode;
		blendFallback = pose.blendFallback;
		blendSpill = pose.blendSpill;
		blendAmount = pose.blendAmount;
	}

	/** The blend mode for drawing a slot's attachment, or a group when it is {@link GroupData#getCombine() combined}: the group's
	 * slots are drawn with their own blend modes to the group's buffer, which is drawn with this blend mode.
	 * <p>
	 * {@link BlendMode#hidden} doesn't draw the slot's attachment or, combined or not, the attachments in the group, eg for a
	 * group's {@link GroupData#getClipSlot() clip slot} or {@link GroupData#getClipGroup() clip group}. See
	 * {@link Slot#isHidden()}.
	 * <p>
	 * A {@link BlendMode#isSpecial() special} mode blends with what the innermost combined group around the slot has drawn below
	 * it, or for a group a combined group earlier in its slots' or attachments' groups, else {@link #getBlendFallback()} is
	 * used. */
	public BlendMode getBlendMode () {
		return blendMode;
	}

	public void setBlendMode (BlendMode blendMode) {
		if (blendMode == null) throw new IllegalArgumentException("blendMode cannot be null.");
		this.blendMode = blendMode;
	}

	/** The blend mode used instead of a {@link BlendMode#isSpecial() special} {@link #getBlendMode()} when the slot or group isn't
	 * in a combined group, or the renderer doesn't support the mode or combined groups: a {@link BlendMode#isSimple() simple}
	 * mode, or {@link BlendMode#hidden} to not draw the slot's attachment or the group's slots. */
	public BlendMode getBlendFallback () {
		return blendFallback;
	}

	public void setBlendFallback (BlendMode blendFallback) {
		if (blendFallback == null) throw new IllegalArgumentException("blendFallback cannot be null.");
		if (blendFallback.isSpecial()) throw new IllegalArgumentException("blendFallback cannot be a special blend mode.");
		this.blendFallback = blendFallback;
	}

	/** For a {@link BlendMode#isSpecial() special} {@link #getBlendMode()}: when false, nothing is drawn where the combined group
	 * has drawn nothing below the slot's attachment or the group. When true, it is drawn as normal there. Canvas renderers always
	 * draw it there. */
	public boolean getBlendSpill () {
		return blendSpill;
	}

	public void setBlendSpill (boolean blendSpill) {
		this.blendSpill = blendSpill;
	}

	/** How much of the blend mode is drawn, 0 to 1, for modes that {@link BlendMode#hasAmount() have an amount}. For
	 * {@link BlendMode#additive} 0 draws as {@link BlendMode#normal}: renderers that can't draw in between draw fully additive
	 * unless this is 0. For special modes it weakens the color within the blend, rather than fading the result as alpha does: 0
	 * leaves what is below unchanged. It doesn't change {@link #getBlendSpill() spill}. Canvas renderers may draw special modes in
	 * full. Default 1. */
	public float getBlendAmount () {
		return blendAmount;
	}

	public void setBlendAmount (float blendAmount) {
		this.blendAmount = blendAmount;
	}
}
