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

import static com.esotericsoftware.spine.utils.SpineUtils.*;

import java.util.Arrays;

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Animation.DeformTimeline;
import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.attachments.Sequence;
import com.esotericsoftware.spine.attachments.VertexAttachment;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.Style;

/** Stores a slot's pose. */
public class SlotPose extends BlendPose implements Pose<SlotPose> {
	final Color color = new Color(1, 1, 1, 1);
	@Null Color darkColor;
	@Null Attachment attachment; // Not used in setup pose.
	int sequenceIndex;

	FloatArray deform; // deformOwned or a constrained pose alias.
	private final FloatArray deformOwned = new FloatArray(0);

	@Null float[] block; // The attachment's setup block (read only), blockOwned, or a constrained pose alias.
	float[] blockOwned = emptyf;

	SlotPose () {
		deform = deformOwned;
	}

	public void set (SlotPose pose) {
		if (pose == null) throw new IllegalArgumentException("pose cannot be null.");
		set(pose, true);

		float[] poseBlock = pose.block;
		if (poseBlock != null && poseBlock == pose.blockOwned) {
			if (blockOwned.length < poseBlock.length)
				blockOwned = Arrays.copyOf(poseBlock, poseBlock.length);
			else
				System.arraycopy(poseBlock, 0, blockOwned, 0, poseBlock.length);
			block = blockOwned;
		}
	}

	void set (SlotPose pose, boolean copyDeform) {
		color.set(pose.color);
		if (darkColor != null) darkColor.set(pose.darkColor);
		attachment = pose.attachment;
		sequenceIndex = pose.sequenceIndex;
		setBlend(pose);

		if (copyDeform) {
			deform = deformOwned;
			deform.size = 0;
			deform.addAll(pose.deform);
		} else
			deform = pose.deform;

		block = pose.block;
	}

	/** The color used to tint the slot's attachment. If {@link #darkColor} is set, this is used as the light color for tint
	 * black. */
	public Color getColor () {
		return color;
	}

	/** The dark color used to tint the slot's attachment for tint black, or null if tint black is not used. The dark color's alpha
	 * is not used. */
	public @Null Color getDarkColor () {
		return darkColor;
	}

	/** Sets the dark color, or null to disable tint black. All of a slot's poses must agree whether a dark color is used: set on
	 * the setup pose before skeletons are constructed. */
	public void setDarkColor (@Null Color darkColor) {
		this.darkColor = darkColor;
	}

	/** The current attachment for the slot, or null if the slot has no attachment. */
	public @Null Attachment getAttachment () {
		return attachment;
	}

	/** Sets the slot's attachment and, if the attachment changed, resets {@link #sequenceIndex}, resets the {@link #getBlock()
	 * block} to the new attachment's setup values, and clears the {@link #deform}. The deform is not cleared if the old attachment
	 * has the same {@link VertexAttachment#getTimelineAttachment()} as the specified attachment. */
	public void setAttachment (@Null Attachment attachment) {
		if (this.attachment == attachment) return;
		if (!(attachment instanceof VertexAttachment anew) || !(this.attachment instanceof VertexAttachment aold)
			|| anew.getTimelineAttachment() != aold.getTimelineAttachment()) {
			deform = deformOwned;
			deform.clear();
		}
		block = attachment != null ? attachment.getSetupBlock() : null;
		this.attachment = attachment;
		sequenceIndex = -1;
	}

	/** The index of the texture region to display when the slot's attachment has a {@link Sequence}. -1 represents the
	 * {@link Sequence#getSetupIndex()}. */
	public int getSequenceIndex () {
		return sequenceIndex;
	}

	public void setSequenceIndex (int sequenceIndex) {
		this.sequenceIndex = sequenceIndex;
	}

	/** Values to deform the slot's attachment. For unweighted vertices, which come first, the entries are local positions. For
	 * weighted vertices, the entries are offsets added to the vertices' local positions.
	 * <p>
	 * See {@link VertexAttachment#computeWorldVertices(Skeleton, Slot, int, int, float[], int)} and {@link DeformTimeline}. */
	public FloatArray getDeform () {
		return deform;
	}

	/** @param copy False when all values will be replaced, so an aliased deform is not copied. */
	FloatArray writableDeform (boolean copy) {
		FloatArray deform = this.deform;
		if (deform != deformOwned) {
			if (copy) {
				deformOwned.clear();
				deformOwned.addAll(deform);
			}
			this.deform = deform = deformOwned;
		}
		return deform;
	}

	/** The values of the attachment's keyable properties for this slot: the attachment's {@link Attachment#getSetupBlock() setup
	 * block} until a slot value is written, then the slot's own copy. Null when the attachment has none. Read only while aliasing
	 * the setup block, write through {@link #setBlockValue(int, float)} or {@link #writableBlock()}. May be longer than the
	 * attachment's block.
	 * <p>
	 * See {@link ShapeAttachment} and {@link ScissorAttachment}. */
	public @Null float[] getBlock () {
		return block;
	}

	/** Writes a keyable property for this slot ({@link #writableBlock()}), overriding the setup value as timelines do. The block
	 * index addresses the property, eg <code>stroke.getBlockIndex() + Stroke.WIDTH</code>, {@link Style#getBlockFeather()},
	 * or {@link ScissorAttachment#WIDTH}. */
	public void setBlockValue (int blockIndex, float value) {
		writableBlock()[blockIndex] = value;
	}

	/** Ensures the block is the slot's own writable copy, copying setup values on first use (copy on write). The slot's attachment
	 * must have a {@link Attachment#getSetupBlock() setup block}. */
	public float[] writableBlock () {
		float[] block = this.block;
		if (block != blockOwned) {
			if (blockOwned.length < block.length)
				blockOwned = Arrays.copyOf(block, block.length);
			else
				System.arraycopy(block, 0, blockOwned, 0, block.length);
			this.block = blockOwned;
		}
		return this.block;
	}

	/** Sets the block to setup pose values. */
	public void setupPoseBlock () {
		if (attachment != null) block = attachment.getSetupBlock();
	}
}
