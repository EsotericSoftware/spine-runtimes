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

import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.attachments.Attachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.VertexAttachment;
import com.esotericsoftware.spine.vector.ShapeAttachment;

/** A world transform read from 3 vertices of a vertex attachment, used instead of a bone as the source of a
 * {@link TransformConstraint} or {@link Slider}. The position is the weighted sum of the vertices. The rotation, scale, and
 * shear map the {@link #getReference() reference} edges to the vertices' current world edges. */
public class VertexSource {
	final SlotData slot;
	VertexAttachment attachment;
	final int[] vertices = new int[3];
	float weight1, weight2;
	final float[] reference = new float[4];
	float ia, ib, ic, id;
	/** Per vertex: the bones index of its influence count (-1 when unweighted), its vertices index, and its deform index. */
	private final int[] offsets = new int[9];

	public VertexSource (SlotData slot, VertexAttachment attachment) {
		if (slot == null) throw new IllegalArgumentException("slot cannot be null.");
		if (attachment == null) throw new IllegalArgumentException("attachment cannot be null.");
		this.slot = slot;
		this.attachment = attachment;
	}

	/** Sets {@code out}'s world transform from the vertices, validating the bones read. Returns false when the slot's applied
	 * attachment doesn't {@link #matches(Attachment) match}.
	 * @param world Scratch for 6 floats. */
	public boolean worldTransform (Skeleton skeleton, Slot slot, BonePose out, float[] world) {
		Attachment applied = slot.appliedPose.attachment;
		if (!matches(applied)) return false;
		var attachment = (VertexAttachment)applied;
		BonePose slotBone = slot.bone.appliedPose;
		slotBone.validateWorldTransform(skeleton);
		FloatArray deform = deform(slot, attachment);
		vertex(skeleton, attachment, slotBone, deform, 0, world);
		vertex(skeleton, attachment, slotBone, deform, 1, world);
		vertex(skeleton, attachment, slotBone, deform, 2, world);
		float x1 = world[0], y1 = world[1], x2 = world[2], y2 = world[3], x3 = world[4], y3 = world[5];
		float e1x = x2 - x1, e1y = y2 - y1, e2x = x3 - x1, e2y = y3 - y1;
		out.a = e1x * ia + e2x * ic;
		out.b = e1x * ib + e2x * id;
		out.c = e1y * ia + e2y * ic;
		out.d = e1y * ib + e2y * id;
		float weight3 = 1 - weight1 - weight2;
		out.worldX = x1 * weight1 + x2 * weight2 + x3 * weight3;
		out.worldY = y1 * weight1 + y2 * weight2 + y3 * weight3;
		return true;
	}

	private void vertex (Skeleton skeleton, VertexAttachment attachment, BonePose slotBone, FloatArray deformArray, int i,
		float[] world) {
		int o = i * 3, b = offsets[o], v = offsets[o + 1], w = i << 1;
		float[] vertices = attachment.getVertices();
		if (b == -1) {
			float[] source = deformArray.size > 0 ? deformArray.items : vertices; // Deform is absolute.
			float x = source[v], y = source[v + 1];
			world[w] = x * slotBone.a + y * slotBone.b + slotBone.worldX;
			world[w + 1] = x * slotBone.c + y * slotBone.d + slotBone.worldY;
			return;
		}
		Bone[] skeletonBones = skeleton.bones.items;
		int[] bones = attachment.getBones();
		float[] deform = deformArray.size > 0 ? deformArray.items : null;
		float wx = 0, wy = 0;
		int n = bones[b++];
		for (int f = offsets[o + 2], end = b + n; b < end; b++, v += 3, f += 2) {
			BonePose bone = skeletonBones[bones[b]].appliedPose;
			bone.validateWorldTransform(skeleton);
			float vx = vertices[v], vy = vertices[v + 1], weight = vertices[v + 2];
			if (deform != null) {
				vx += deform[f];
				vy += deform[f + 1];
			}
			wx += (vx * bone.a + vy * bone.b + bone.worldX) * weight;
			wy += (vx * bone.c + vy * bone.d + bone.worldY) * weight;
		}
		world[w] = wx;
		world[w + 1] = wy;
	}

	/** Returns the deform for the vertices, empty for none. */
	protected FloatArray deform (Slot slot, VertexAttachment attachment) {
		return slot.appliedPose.deform;
	}

	/** Returns true if the attachment is the {@link #getAttachment() attachment} or a linked mesh or shape of it. */
	public boolean matches (@Null Attachment attachment) {
		if (attachment == this.attachment) return true;
		if (attachment instanceof MeshAttachment mesh) return mesh.getSourceMesh() == this.attachment;
		if (attachment instanceof ShapeAttachment shape) return shape.getSourceShape() == this.attachment;
		return false;
	}

	/** Computes derived data. Call after changing the attachment, the {@link #getVertices() vertices}, or the attachment's
	 * vertices or bones. */
	public void update () {
		VertexAttachment attachment = this.attachment;
		int unweighted = attachment.getUnweightedVertexCount() >> 1, count = attachment.getWorldVerticesLength() >> 1;
		int[] bones = attachment.getBones();
		for (int i = 0, o = 0; i < 3; i++, o += 3) {
			int vertex = vertices[i];
			if (vertex < 0 || vertex >= count)
				throw new IllegalStateException("Invalid vertex " + vertex + " for attachment with " + count + " vertices.");
			if (vertex < unweighted) {
				offsets[o] = -1;
				offsets[o + 1] = vertex << 1;
				continue;
			}
			int b = 0, v = unweighted << 1, f = v;
			for (int n = vertex - unweighted; n > 0; n--) {
				int influences = bones[b];
				b += influences + 1;
				v += influences * 3;
				f += influences << 1;
			}
			offsets[o] = b;
			offsets[o + 1] = v;
			offsets[o + 2] = f;
		}
	}

	/** The slot whose attachment provides the vertices. */
	public SlotData getSlot () {
		return slot;
	}

	/** The attachment providing the vertices. Call {@link #update()} after changing. */
	public VertexAttachment getAttachment () {
		return attachment;
	}

	public void setAttachment (VertexAttachment attachment) {
		if (attachment == null) throw new IllegalArgumentException("attachment cannot be null.");
		this.attachment = attachment;
	}

	/** The indices of the 3 vertices. Call {@link #update()} after changing. */
	public int[] getVertices () {
		return vertices;
	}

	/** The weight of the first vertex for the position. */
	public float getWeight1 () {
		return weight1;
	}

	/** The weight of the second vertex for the position. The third vertex has the remaining weight. */
	public float getWeight2 () {
		return weight2;
	}

	public void setWeights (float weight1, float weight2) {
		this.weight1 = weight1;
		this.weight2 = weight2;
	}

	/** The edges from the first vertex to the second and third that give the slot bone's transform, in its coordinate system:
	 * {@code x1, y1, x2, y2}. */
	public float[] getReference () {
		return reference;
	}

	public void setReference (float x1, float y1, float x2, float y2) {
		reference[0] = x1;
		reference[1] = y1;
		reference[2] = x2;
		reference[3] = y2;
		float det = 1 / (x1 * y2 - x2 * y1);
		ia = y2 * det;
		ib = -x2 * det;
		ic = -y1 * det;
		id = x1 * det;
	}
}
