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

package com.esotericsoftware.spine.attachments;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.BonePose;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.SlotData;
import com.esotericsoftware.spine.SlotPose;

/** An axis aligned rectangle that clips the rendering of other attachments in window space, as a GPU scissor does. The rectangle
 * follows the world position of the slot's bone but not its rotation, scale, or shear, and is scaled by the skeleton's scale. The
 * size is keyable: {@link SlotPose#getBlock()} holds the width and height. */
public class ScissorAttachment extends Attachment {
	/** Block indices. */
	static public final int WIDTH = 0, HEIGHT = 1;

	@Null SlotData endSlot;
	float x, y;
	final float[] setupBlock = new float[2];

	// Nonessential.
	final Color color = new Color(0.8785f, 0.6118f, 0.1648f, 1); // e09c2aff

	public ScissorAttachment (String name) {
		super(name);
	}

	/** Copy constructor. */
	protected ScissorAttachment (ScissorAttachment other) {
		super(other);
		endSlot = other.endSlot;
		x = other.x;
		y = other.y;
		setupBlock[WIDTH] = other.setupBlock[WIDTH];
		setupBlock[HEIGHT] = other.setupBlock[HEIGHT];
		color.set(other.color);
	}

	/** Computes the world rectangle for the slot's pose. The slot's attachment must be this attachment.
	 * @param rectangle Receives the corners x1, y1, x2, y2 at the offset. A negative skeleton scale gives x1 > x2 or y1 > y2. */
	public void computeWorldRectangle (Skeleton skeleton, Slot slot, float[] rectangle, int offset) {
		BonePose bone = slot.getBone().getAppliedPose();
		float[] block = slot.getAppliedPose().getBlock();
		float sx = skeleton.getScaleX(), sy = skeleton.getScaleY();
		float x1 = bone.getWorldX() + x * sx, y1 = bone.getWorldY() + y * sy;
		rectangle[offset] = x1;
		rectangle[offset + 1] = y1;
		rectangle[offset + 2] = x1 + Math.max(block[WIDTH], 0) * sx;
		rectangle[offset + 3] = y1 + Math.max(block[HEIGHT], 0) * sy;
	}

	/** Clipping is performed between the scissor's slot and the end slot. If null, clipping is done until the end of the
	 * skeleton's rendering. */
	public @Null SlotData getEndSlot () {
		return endSlot;
	}

	public void setEndSlot (@Null SlotData endSlot) {
		this.endSlot = endSlot;
	}

	/** The bottom left corner's x position relative to the bone's world position, in skeleton axes. */
	public float getX () {
		return x;
	}

	public void setX (float x) {
		this.x = x;
	}

	/** The bottom left corner's y position relative to the bone's world position, in skeleton axes. */
	public float getY () {
		return y;
	}

	public void setY (float y) {
		this.y = y;
	}

	/** The setup pose width. */
	public float getWidth () {
		return setupBlock[WIDTH];
	}

	public void setWidth (float width) {
		setupBlock[WIDTH] = width;
	}

	/** The setup pose height. */
	public float getHeight () {
		return setupBlock[HEIGHT];
	}

	public void setHeight (float height) {
		setupBlock[HEIGHT] = height;
	}

	/** The setup width and height. */
	public float[] getSetupBlock () {
		return setupBlock;
	}

	/** The color of the scissor attachment as it was in Spine, or a default color if nonessential data was not exported. Scissor
	 * attachments are not usually rendered at runtime. */
	public Color getColor () {
		return color;
	}

	public ScissorAttachment copy () {
		return new ScissorAttachment(this);
	}
}
