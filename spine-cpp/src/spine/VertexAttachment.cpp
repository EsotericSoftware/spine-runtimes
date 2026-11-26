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

#include <spine/VertexAttachment.h>

#include <spine/Bone.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>

using namespace spine;

RTTI_IMPL(VertexAttachment, Attachment)

VertexAttachment::VertexAttachment(const String &name) : Attachment(name), _worldVerticesLength(0), _weightedVertexCount(0), _fixedInfluence(0) {
}

VertexAttachment::~VertexAttachment() {
}

void VertexAttachment::computeWorldVertices(Skeleton &skeleton, Slot &slot, float *worldVertices, int offset) {
	Array<float> &deform = slot.getAppliedPose().getDeform();
	int unweightedCount = (int) getUnweightedVertexCount(), w = offset;
	if (unweightedCount > 0) {
		unweighted(slot, deform, worldVertices, offset, 0, unweightedCount);
		if (_weightedVertexCount == 0) return;
		w += unweightedCount;
	}
	Array<Bone *> &skeletonBones = skeleton.getBones();
	int end = offset + (int) _worldVerticesLength;
	if (deform.size() == 0) {
		switch (_fixedInfluence) {
			case 1:
				fixed1(skeletonBones, worldVertices, w, end, 1, unweightedCount);
				break;
			case 2:
				fixed2(skeletonBones, worldVertices, w, end, 1, unweightedCount);
				break;
			default:
				varied(skeletonBones, worldVertices, w, end, 0, unweightedCount);
		}
	} else {
		switch (_fixedInfluence) {
			case 1:
				fixedDeform1(skeletonBones, deform, worldVertices, w, end, 1, unweightedCount, unweightedCount);
				break;
			case 2:
				fixedDeform2(skeletonBones, deform, worldVertices, w, end, 1, unweightedCount, unweightedCount);
				break;
			default:
				variedDeform(skeletonBones, deform, worldVertices, w, end, 0, unweightedCount, unweightedCount);
		}
	}
}

void VertexAttachment::computeWorldVertices(Skeleton &skeleton, Slot &slot, Array<float> &worldVertices, int offset) {
	computeWorldVertices(skeleton, slot, worldVertices.buffer(), offset);
}

void VertexAttachment::computeWorldVertices(Skeleton &skeleton, Slot &slot, int start, int count, float *worldVertices, int offset) {
	computeWorldVertices(skeleton.getBones(), slot, start, count, worldVertices, offset);
}

void VertexAttachment::computeWorldVertices(Skeleton &skeleton, Slot &slot, int start, int count, Array<float> &worldVertices, int offset) {
	computeWorldVertices(skeleton, slot, start, count, worldVertices.buffer(), offset);
}

void VertexAttachment::computeWorldVertices(Array<Bone *> &skeletonBones, Slot &slot, int start, int count, float *worldVertices, int offset) {
	Array<float> &deform = slot.getAppliedPose().getDeform();
	int unweightedCount = (int) getUnweightedVertexCount();
	if (start < unweightedCount) {
		int n = start + count < unweightedCount ? start + count : unweightedCount;
		unweighted(slot, deform, worldVertices, offset, start, n);
		count -= n - start;
		if (count == 0) return;
		offset += n - start;
		start = n;
	}
	int vertex = (start - unweightedCount) >> 1;
	int skip = influencesBefore(vertex), v = vertex + skip;
	int end = offset + count, b = unweightedCount + skip * 3;
	if (deform.size() == 0) {
		switch (_fixedInfluence) {
			case 1:
				fixed1(skeletonBones, worldVertices, offset, end, v + 1, b);
				break;
			case 2:
				fixed2(skeletonBones, worldVertices, offset, end, v + 1, b);
				break;
			default:
				varied(skeletonBones, worldVertices, offset, end, v, b);
		}
	} else {
		int f = unweightedCount + (skip << 1);
		switch (_fixedInfluence) {
			case 1:
				fixedDeform1(skeletonBones, deform, worldVertices, offset, end, v + 1, b, f);
				break;
			case 2:
				fixedDeform2(skeletonBones, deform, worldVertices, offset, end, v + 1, b, f);
				break;
			default:
				variedDeform(skeletonBones, deform, worldVertices, offset, end, v, b, f);
		}
	}
}

void VertexAttachment::computeWeightedVertices(Array<Bone *> &skeletonBones, int bonesOffset, int verticesOffset, int count, float *worldVertices,
											   int offset) {
	int end = offset + count;
	switch (_fixedInfluence) {
		case 1:
			fixed1(skeletonBones, worldVertices, offset, end, bonesOffset + 1, verticesOffset);
			break;
		case 2:
			fixed2(skeletonBones, worldVertices, offset, end, bonesOffset + 1, verticesOffset);
			break;
		default:
			varied(skeletonBones, worldVertices, offset, end, bonesOffset, verticesOffset);
	}
}

void VertexAttachment::computeWorldVertices(Skeleton &skeleton, Slot &slot, size_t start, size_t count, float *worldVertices, size_t offset,
											size_t stride) {
	if (stride == 2) {
		computeWorldVertices(skeleton, slot, (int) start, (int) count, worldVertices, (int) offset);
		return;
	}
	Array<float> packed;
	packed.setSize(count, 0);
	computeWorldVertices(skeleton, slot, (int) start, (int) count, packed.buffer(), 0);
	for (size_t i = 0, w = offset; i < count; i += 2, w += stride) {
		worldVertices[w] = packed[i];
		worldVertices[w + 1] = packed[i + 1];
	}
}

void VertexAttachment::computeWorldVertices(Skeleton &skeleton, Slot &slot, size_t start, size_t count, Array<float> &worldVertices, size_t offset,
											size_t stride) {
	computeWorldVertices(skeleton, slot, start, count, worldVertices.buffer(), offset, stride);
}

void VertexAttachment::unweighted(Slot &slot, Array<float> &deform, float *worldVertices, int w, int v, int n) {
	Array<float> &source = deform.size() > 0 ? deform : _vertices;
	BonePose &bone = slot.getBone().getAppliedPose();
	float x = bone.getWorldX(), y = bone.getWorldY();
	float a = bone.getA(), b = bone.getB(), c = bone.getC(), d = bone.getD();
	for (; v < n; v += 2, w += 2) {
		float vx = source[v], vy = source[v + 1];
		worldVertices[w] = vx * a + vy * b + x;
		worldVertices[w + 1] = vx * c + vy * d + y;
	}
}

void VertexAttachment::fixed1(Array<Bone *> &skeletonBones, float *worldVertices, int w, int end, int v, int b) {
	for (; w < end; w += 2, v += 2, b += 3) {
		BonePose &bone = skeletonBones[_bones[v]]->getAppliedPose();
		float vx = _vertices[b], vy = _vertices[b + 1], weight = _vertices[b + 2];
		worldVertices[w] = (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
		worldVertices[w + 1] = (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
	}
}

void VertexAttachment::fixedDeform1(Array<Bone *> &skeletonBones, Array<float> &deform, float *worldVertices, int w, int end, int v, int b, int f) {
	for (; w < end; w += 2, v += 2, b += 3, f += 2) {
		BonePose &bone = skeletonBones[_bones[v]]->getAppliedPose();
		float vx = _vertices[b] + deform[f], vy = _vertices[b + 1] + deform[f + 1], weight = _vertices[b + 2];
		worldVertices[w] = (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
		worldVertices[w + 1] = (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
	}
}

void VertexAttachment::fixed2(Array<Bone *> &skeletonBones, float *worldVertices, int w, int end, int v, int b) {
	for (; w < end; w += 2, v += 3, b += 6) {
		BonePose &bone1 = skeletonBones[_bones[v]]->getAppliedPose();
		BonePose &bone2 = skeletonBones[_bones[v + 1]]->getAppliedPose();
		float vx1 = _vertices[b], vy1 = _vertices[b + 1], weight1 = _vertices[b + 2];
		float vx2 = _vertices[b + 3], vy2 = _vertices[b + 4], weight2 = _vertices[b + 5];
		worldVertices[w] = (vx1 * bone1.getA() + vy1 * bone1.getB() + bone1.getWorldX()) * weight1 +
			(vx2 * bone2.getA() + vy2 * bone2.getB() + bone2.getWorldX()) * weight2;
		worldVertices[w + 1] = (vx1 * bone1.getC() + vy1 * bone1.getD() + bone1.getWorldY()) * weight1 +
			(vx2 * bone2.getC() + vy2 * bone2.getD() + bone2.getWorldY()) * weight2;
	}
}

void VertexAttachment::fixedDeform2(Array<Bone *> &skeletonBones, Array<float> &deform, float *worldVertices, int w, int end, int v, int b, int f) {
	for (; w < end; w += 2, v += 3, b += 6, f += 4) {
		BonePose &bone1 = skeletonBones[_bones[v]]->getAppliedPose();
		BonePose &bone2 = skeletonBones[_bones[v + 1]]->getAppliedPose();
		float vx1 = _vertices[b] + deform[f], vy1 = _vertices[b + 1] + deform[f + 1], weight1 = _vertices[b + 2];
		float vx2 = _vertices[b + 3] + deform[f + 2], vy2 = _vertices[b + 4] + deform[f + 3], weight2 = _vertices[b + 5];
		worldVertices[w] = (vx1 * bone1.getA() + vy1 * bone1.getB() + bone1.getWorldX()) * weight1 +
			(vx2 * bone2.getA() + vy2 * bone2.getB() + bone2.getWorldX()) * weight2;
		worldVertices[w + 1] = (vx1 * bone1.getC() + vy1 * bone1.getD() + bone1.getWorldY()) * weight1 +
			(vx2 * bone2.getC() + vy2 * bone2.getD() + bone2.getWorldY()) * weight2;
	}
}

void VertexAttachment::varied(Array<Bone *> &skeletonBones, float *worldVertices, int w, int end, int v, int b) {
	for (; w < end; w += 2) {
		float wx = 0, wy = 0;
		int n = _bones[v++];
		for (int nn = v + n; v < nn; v++, b += 3) {
			BonePose &bone = skeletonBones[_bones[v]]->getAppliedPose();
			float vx = _vertices[b], vy = _vertices[b + 1], weight = _vertices[b + 2];
			wx += (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
			wy += (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
		}
		worldVertices[w] = wx;
		worldVertices[w + 1] = wy;
	}
}

void VertexAttachment::variedDeform(Array<Bone *> &skeletonBones, Array<float> &deform, float *worldVertices, int w, int end, int v, int b, int f) {
	for (; w < end; w += 2) {
		float wx = 0, wy = 0;
		int n = _bones[v++];
		for (int nn = v + n; v < nn; v++, b += 3, f += 2) {
			BonePose &bone = skeletonBones[_bones[v]]->getAppliedPose();
			float vx = _vertices[b] + deform[f], vy = _vertices[b + 1] + deform[f + 1], weight = _vertices[b + 2];
			wx += (vx * bone.getA() + vy * bone.getB() + bone.getWorldX()) * weight;
			wy += (vx * bone.getC() + vy * bone.getD() + bone.getWorldY()) * weight;
		}
		worldVertices[w] = wx;
		worldVertices[w + 1] = wy;
	}
}

int VertexAttachment::influencesBefore(int vertex) {
	if (_fixedInfluence != 0) return vertex * _fixedInfluence;
	int skip = 0;
	for (int v = 0; vertex > 0; vertex--) {
		int n = _bones[v];
		v += n + 1;
		skip += n;
	}
	return skip;
}

Array<int> &VertexAttachment::getBones() {
	return _bones;
}

void VertexAttachment::setBones(Array<int> &bones) {
	_bones.clearAndAddAll(bones);
	int influenceCount = 0;
	if (_bones.size() > 0 && _bones[0] > 0) {
		influenceCount = _bones[0];
		for (size_t i = 0, n = _bones.size(); i < n; i += influenceCount + 1) {
			if (_bones[i] != influenceCount) {
				influenceCount = 0;
				break;
			}
		}
	}
	_fixedInfluence = influenceCount;
}

Array<float> &VertexAttachment::getVertices() {
	return _vertices;
}

void VertexAttachment::setVertices(Array<float> &vertices) {
	_vertices.clearAndAddAll(vertices);
}

size_t VertexAttachment::getWorldVerticesLength() {
	return _worldVerticesLength;
}

void VertexAttachment::setWorldVerticesLength(size_t value) {
	_worldVerticesLength = value;
}

size_t VertexAttachment::getWeightedVertexCount() {
	return _weightedVertexCount;
}

void VertexAttachment::setWeightedVertexCount(size_t value) {
	_weightedVertexCount = value;
}

size_t VertexAttachment::getUnweightedVertexCount() {
	return _worldVerticesLength - _weightedVertexCount;
}

size_t VertexAttachment::getDeformLength() {
	size_t unweightedCount = getUnweightedVertexCount();
	return unweightedCount + (_vertices.size() - unweightedCount) / 3 * 2;
}

void VertexAttachment::copyTo(VertexAttachment &other) {
	Attachment::copyTo(other);
	other._bones.clearAndAddAll(_bones);
	other._vertices.clearAndAddAll(_vertices);
	other._worldVerticesLength = _worldVerticesLength;
	other._weightedVertexCount = _weightedVertexCount;
	other._fixedInfluence = _fixedInfluence;
}
