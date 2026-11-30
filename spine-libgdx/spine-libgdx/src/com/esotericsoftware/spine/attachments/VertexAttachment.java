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

import java.util.Arrays;

import com.badlogic.gdx.utils.FloatArray;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Bone;
import com.esotericsoftware.spine.BonePose;
import com.esotericsoftware.spine.Skeleton;
import com.esotericsoftware.spine.Slot;
import com.esotericsoftware.spine.SlotPose;

/** Base class for an attachment with vertices that are transformed by one or more bones and can be deformed by
 * {@link SlotPose#getDeform()}. */
abstract public class VertexAttachment extends Attachment {
	@Null int[] bones;
	float[] vertices;
	int worldVerticesLength, weightedVertexCount;
	int fixedInfluence; // Influence count when all weighted vertices share it, else 0. Derived by setBones.

	public VertexAttachment (String name) {
		super(name);
	}

	/** Copy constructor. */
	public VertexAttachment (VertexAttachment other) {
		super(other);

		if (other.bones != null) bones = Arrays.copyOf(other.bones, other.bones.length);
		if (other.vertices != null) vertices = Arrays.copyOf(other.vertices, other.vertices.length);
		worldVerticesLength = other.worldVerticesLength;
		weightedVertexCount = other.weightedVertexCount;
		fixedInfluence = other.fixedInfluence;
	}

	/** Transforms all of the attachment's local {@link #vertices} to world coordinates, writing x,y pairs. Equivalent to
	 * {@link #computeWorldVertices(Skeleton, Slot, int, int, float[], int)} with the full range.
	 * @param worldVertices The output world vertices. Must have a length >= <code>offset</code> + {@link #worldVerticesLength}.
	 * @param offset The <code>worldVertices</code> index to begin writing values. */
	public void computeWorldVertices (Skeleton skeleton, Slot slot, float[] worldVertices, int offset) {
		FloatArray deformArray = slot.getAppliedPose().getDeform();
		int unweighted = worldVerticesLength - weightedVertexCount, w = offset;
		if (unweighted > 0) {
			unweighted(slot, deformArray, worldVertices, offset, 0, unweighted);
			if (weightedVertexCount == 0) return;
			w += unweighted;
		}
		Bone[] skeletonBones = skeleton.getBones().items;
		int end = offset + worldVerticesLength;
		if (deformArray.size == 0) {
			switch (fixedInfluence) {
			case 1 -> fixed1(skeletonBones, worldVertices, w, end, 1, unweighted);
			case 2 -> fixed2(skeletonBones, worldVertices, w, end, 1, unweighted);
			default -> varied(skeletonBones, worldVertices, w, end, 0, unweighted);
			}
		} else {
			float[] deform = deformArray.items;
			switch (fixedInfluence) {
			case 1 -> fixedDeform1(skeletonBones, deform, worldVertices, w, end, 1, unweighted, unweighted);
			case 2 -> fixedDeform2(skeletonBones, deform, worldVertices, w, end, 1, unweighted, unweighted);
			default -> variedDeform(skeletonBones, deform, worldVertices, w, end, 0, unweighted, unweighted);
			}
		}
	}

	/** Transforms a range of the attachment's local {@link #vertices} to world coordinates, writing x,y pairs. If
	 * {@link SlotPose#getDeform()} is not empty, it is used to deform the vertices. To transform all vertices, use
	 * {@link #computeWorldVertices(Skeleton, Slot, float[], int)} instead.
	 * <p>
	 * See <a href="https://esotericsoftware.com/spine-runtime-skeletons#World-transforms">World transforms</a> in the Spine
	 * Runtimes Guide.
	 * @param start The index of the first world vertex value to transform. Each vertex has 2 values, x and y.
	 * @param count The number of world vertex values to output. Must be <= {@link #worldVerticesLength} - <code>start</code>.
	 * @param worldVertices The output world vertices. Must have a length >= <code>offset</code> + <code>count</code>.
	 * @param offset The <code>worldVertices</code> index to begin writing values. */
	public void computeWorldVertices (Skeleton skeleton, Slot slot, int start, int count, float[] worldVertices, int offset) {
		computeWorldVertices(skeleton.getBones().items, slot, start, count, worldVertices, offset);
	}

	/** {@link #computeWorldVertices(Skeleton, Slot, int, int, float[], int)} with the weighted vertices transformed by the given
	 * bones instead of the skeleton's. Bones with transforms relative to another space give weighted vertices in that space.
	 * Unweighted vertices always use the slot's bone.
	 * @param skeletonBones Indexed like {@link Skeleton#getBones()}. */
	public void computeWorldVertices (Bone[] skeletonBones, Slot slot, int start, int count, float[] worldVertices, int offset) {
		FloatArray deformArray = slot.getAppliedPose().getDeform();
		int unweighted = worldVerticesLength - weightedVertexCount;
		if (start < unweighted) {
			int n = Math.min(start + count, unweighted);
			unweighted(slot, deformArray, worldVertices, offset, start, n);
			count -= n - start;
			if (count == 0) return;
			offset += n - start;
			start = n;
		}
		int vertex = (start - unweighted) >> 1, skip = influencesBefore(vertex), v = vertex + skip;
		int end = offset + count, b = unweighted + skip * 3;
		if (deformArray.size == 0) {
			switch (fixedInfluence) {
			case 1 -> fixed1(skeletonBones, worldVertices, offset, end, v + 1, b);
			case 2 -> fixed2(skeletonBones, worldVertices, offset, end, v + 1, b);
			default -> varied(skeletonBones, worldVertices, offset, end, v, b);
			}
		} else {
			float[] deform = deformArray.items;
			int f = unweighted + (skip << 1);
			switch (fixedInfluence) {
			case 1 -> fixedDeform1(skeletonBones, deform, worldVertices, offset, end, v + 1, b, f);
			case 2 -> fixedDeform2(skeletonBones, deform, worldVertices, offset, end, v + 1, b, f);
			default -> variedDeform(skeletonBones, deform, worldVertices, offset, end, v, b, f);
			}
		}
	}

	/** Transforms weighted vertices without deform, like {@link #computeWorldVertices(Bone[], Slot, int, int, float[], int)}, but
	 * starting at a vertex's offsets that the caller computed once instead of walking the influences of every vertex before it.
	 * @param bonesOffset The {@link #getBones()} index of the first vertex's influence count.
	 * @param verticesOffset The {@link #getVertices()} index of the first vertex's first influence.
	 * @param count The number of world vertex values to output. */
	public void computeWeightedVertices (Bone[] skeletonBones, int bonesOffset, int verticesOffset, int count,
		float[] worldVertices, int offset) {
		int end = offset + count;
		switch (fixedInfluence) {
		case 1 -> fixed1(skeletonBones, worldVertices, offset, end, bonesOffset + 1, verticesOffset);
		case 2 -> fixed2(skeletonBones, worldVertices, offset, end, bonesOffset + 1, verticesOffset);
		default -> varied(skeletonBones, worldVertices, offset, end, bonesOffset, verticesOffset);
		}
	}

	private void unweighted (Slot slot, FloatArray deformArray, float[] worldVertices, int w, int v, int n) {
		float[] source = deformArray.size > 0 ? deformArray.items : vertices; // x,y transformed by slot bone, deform absolute.
		BonePose bone = slot.getBone().getAppliedPose();
		float x = bone.getWorldX(), y = bone.getWorldY();
		float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
		for (; v < n; v += 2, w += 2) {
			float vx = source[v], vy = source[v + 1];
			worldVertices[w] = vx * a + vy * b + x;
			worldVertices[w + 1] = vx * c + vy * d + y;
		}
	}

	private void fixed1 (Bone[] skeletonBones, float[] worldVertices, int w, int end, int v, int b) {
		float[] vertices = this.vertices;
		int[] bones = this.bones;
		for (; w < end; w += 2, v += 2, b += 3) {
			BonePose bone = skeletonBones[bones[v]].getAppliedPose();
			float vx = vertices[b], vy = vertices[b + 1], weight = vertices[b + 2];
			worldVertices[w] = (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
			worldVertices[w + 1] = (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
		}
	}

	private void fixedDeform1 (Bone[] skeletonBones, float[] deform, float[] worldVertices, int w, int end, int v, int b, int f) {
		float[] vertices = this.vertices;
		int[] bones = this.bones;
		for (; w < end; w += 2, v += 2, b += 3, f += 2) {
			BonePose bone = skeletonBones[bones[v]].getAppliedPose();
			float vx = vertices[b] + deform[f], vy = vertices[b + 1] + deform[f + 1], weight = vertices[b + 2];
			worldVertices[w] = (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
			worldVertices[w + 1] = (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
		}
	}

	private void fixed2 (Bone[] skeletonBones, float[] worldVertices, int w, int end, int v, int b) {
		float[] vertices = this.vertices;
		int[] bones = this.bones;
		for (; w < end; w += 2, v += 3, b += 6) {
			BonePose bone1 = skeletonBones[bones[v]].getAppliedPose(), bone2 = skeletonBones[bones[v + 1]].getAppliedPose();
			float vx1 = vertices[b], vy1 = vertices[b + 1], weight1 = vertices[b + 2];
			float vx2 = vertices[b + 3], vy2 = vertices[b + 4], weight2 = vertices[b + 5];
			worldVertices[w] = (vx1 * bone1.getA() + vy1 * bone1.getB() + bone1.getWorldX()) * weight1
				+ (vx2 * bone2.getA() + vy2 * bone2.getB() + bone2.getWorldX()) * weight2;
			worldVertices[w + 1] = (vx1 * bone1.getC() + vy1 * bone1.getD() + bone1.getWorldY()) * weight1
				+ (vx2 * bone2.getC() + vy2 * bone2.getD() + bone2.getWorldY()) * weight2;
		}
	}

	private void fixedDeform2 (Bone[] skeletonBones, float[] deform, float[] worldVertices, int w, int end, int v, int b, int f) {
		float[] vertices = this.vertices;
		int[] bones = this.bones;
		for (; w < end; w += 2, v += 3, b += 6, f += 4) {
			BonePose bone1 = skeletonBones[bones[v]].getAppliedPose(), bone2 = skeletonBones[bones[v + 1]].getAppliedPose();
			float vx1 = vertices[b] + deform[f], vy1 = vertices[b + 1] + deform[f + 1], weight1 = vertices[b + 2];
			float vx2 = vertices[b + 3] + deform[f + 2], vy2 = vertices[b + 4] + deform[f + 3], weight2 = vertices[b + 5];
			worldVertices[w] = (vx1 * bone1.getA() + vy1 * bone1.getB() + bone1.getWorldX()) * weight1
				+ (vx2 * bone2.getA() + vy2 * bone2.getB() + bone2.getWorldX()) * weight2;
			worldVertices[w + 1] = (vx1 * bone1.getC() + vy1 * bone1.getD() + bone1.getWorldY()) * weight1
				+ (vx2 * bone2.getC() + vy2 * bone2.getD() + bone2.getWorldY()) * weight2;
		}
	}

	private void varied (Bone[] skeletonBones, float[] worldVertices, int w, int end, int v, int b) {
		float[] vertices = this.vertices;
		int[] bones = this.bones;
		for (; w < end; w += 2) {
			float wx, wy;
			int n = bones[v++];
			switch (n) {
			case 1 -> {
				BonePose bone = skeletonBones[bones[v++]].getAppliedPose();
				float vx = vertices[b], vy = vertices[b + 1], weight = vertices[b + 2];
				b += 3;
				wx = (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
				wy = (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
			}
			case 2 -> {
				BonePose bone1 = skeletonBones[bones[v]].getAppliedPose(), bone2 = skeletonBones[bones[v + 1]].getAppliedPose();
				v += 2;
				float vx1 = vertices[b], vy1 = vertices[b + 1], weight1 = vertices[b + 2];
				float vx2 = vertices[b + 3], vy2 = vertices[b + 4], weight2 = vertices[b + 5];
				b += 6;
				wx = (vx1 * bone1.getA() + vy1 * bone1.getB() + bone1.getWorldX()) * weight1
					+ (vx2 * bone2.getA() + vy2 * bone2.getB() + bone2.getWorldX()) * weight2;
				wy = (vx1 * bone1.getC() + vy1 * bone1.getD() + bone1.getWorldY()) * weight1
					+ (vx2 * bone2.getC() + vy2 * bone2.getD() + bone2.getWorldY()) * weight2;
			}
			default -> {
				wx = 0;
				wy = 0;
				for (int nn = v + n; v < nn; v++, b += 3) {
					BonePose bone = skeletonBones[bones[v]].getAppliedPose();
					float vx = vertices[b], vy = vertices[b + 1], weight = vertices[b + 2];
					wx += (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
					wy += (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
				}
			}
			}
			worldVertices[w] = wx;
			worldVertices[w + 1] = wy;
		}
	}

	private void variedDeform (Bone[] skeletonBones, float[] deform, float[] worldVertices, int w, int end, int v, int b, int f) {
		float[] vertices = this.vertices;
		int[] bones = this.bones;
		for (; w < end; w += 2) {
			float wx, wy;
			int n = bones[v++];
			switch (n) {
			case 1 -> {
				BonePose bone = skeletonBones[bones[v++]].getAppliedPose();
				float vx = vertices[b] + deform[f], vy = vertices[b + 1] + deform[f + 1], weight = vertices[b + 2];
				b += 3;
				f += 2;
				wx = (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
				wy = (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
			}
			case 2 -> {
				BonePose bone1 = skeletonBones[bones[v]].getAppliedPose(), bone2 = skeletonBones[bones[v + 1]].getAppliedPose();
				v += 2;
				float vx1 = vertices[b] + deform[f], vy1 = vertices[b + 1] + deform[f + 1], weight1 = vertices[b + 2];
				float vx2 = vertices[b + 3] + deform[f + 2], vy2 = vertices[b + 4] + deform[f + 3], weight2 = vertices[b + 5];
				b += 6;
				f += 4;
				wx = (vx1 * bone1.getA() + vy1 * bone1.getB() + bone1.getWorldX()) * weight1
					+ (vx2 * bone2.getA() + vy2 * bone2.getB() + bone2.getWorldX()) * weight2;
				wy = (vx1 * bone1.getC() + vy1 * bone1.getD() + bone1.getWorldY()) * weight1
					+ (vx2 * bone2.getC() + vy2 * bone2.getD() + bone2.getWorldY()) * weight2;
			}
			default -> {
				wx = 0;
				wy = 0;
				for (int nn = v + n; v < nn; v++, b += 3, f += 2) {
					BonePose bone = skeletonBones[bones[v]].getAppliedPose();
					float vx = vertices[b] + deform[f], vy = vertices[b + 1] + deform[f + 1], weight = vertices[b + 2];
					wx += (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
					wy += (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
				}
			}
			}
			worldVertices[w] = wx;
			worldVertices[w + 1] = wy;
		}
	}

	private int influencesBefore (int vertex) {
		if (fixedInfluence != 0) return vertex * fixedInfluence;
		int[] bones = this.bones;
		int skip = 0;
		for (int v = 0; vertex > 0; vertex--) {
			int n = bones[v];
			v += n + 1;
			skip += n;
		}
		return skip;
	}

	/** The bones that affect weighted vertices, or null when {@link #getWeightedVertexCount()} is zero. The entries are, for each
	 * weighted vertex, the number of bones affecting the vertex followed by that many bone indices, which is
	 * {@link Skeleton#getBones()} index. If the entries are changed in place, call {@link #setBones(int[])} to update derived
	 * state. */
	public @Null int[] getBones () {
		return bones;
	}

	/** @param bones Null if this attachment has no weighted vertices. */
	public void setBones (@Null int[] bones) {
		this.bones = bones;
		int influenceCount = 0;
		if (bones != null && bones.length > 0 && bones[0] > 0) {
			influenceCount = bones[0];
			for (int i = 0, n = bones.length; i < n; i += influenceCount + 1) {
				if (bones[i] != influenceCount) {
					influenceCount = 0;
					break;
				}
			}
		}
		fixedInfluence = influenceCount;
	}

	/** The vertex values: first {@link #getUnweightedVertexCount()} values are {@code x,y} pairs for the unweighted vertices, in
	 * the slot bone's coordinate system. The remaining values are {@code x,y,weight} triplets for each bone affecting each
	 * weighted vertex. */
	public float[] getVertices () {
		return vertices;
	}

	public void setVertices (float[] vertices) {
		this.vertices = vertices;
	}

	/** The maximum number of world vertex values that can be output by
	 * {@link #computeWorldVertices(Skeleton, Slot, int, int, float[], int)} using the <code>count</code> parameter. */
	public int getWorldVerticesLength () {
		return worldVerticesLength;
	}

	public void setWorldVerticesLength (int worldVerticesLength) {
		this.worldVerticesLength = worldVerticesLength;
	}

	/** The number of weighted vertices, in world vertex values (2 per vertex). Weighted vertices are at the end of
	 * {@link #getVertices()}, stored as influence triplets. */
	public int getWeightedVertexCount () {
		return weightedVertexCount;
	}

	public void setWeightedVertexCount (int weightedVertexCount) {
		this.weightedVertexCount = weightedVertexCount;
	}

	/** The number of unweighted vertices, in world vertex values (2 per vertex): the x,y pairs at the start of
	 * {@link #getVertices()}. */
	public int getUnweightedVertexCount () {
		return worldVerticesLength - weightedVertexCount;
	}

	/** The number of {@link SlotPose#getDeform()} values {@link #vertices} requires. */
	public int getDeformLength () {
		int unweighted = worldVerticesLength - weightedVertexCount;
		return unweighted + (vertices.length - unweighted) / 3 * 2;
	}
}
