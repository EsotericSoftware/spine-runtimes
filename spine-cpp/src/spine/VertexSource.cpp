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

#include <spine/VertexSource.h>

#include <spine/Bone.h>
#include <spine/MeshAttachment.h>
#include <spine/ShapeAttachment.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>

using namespace spine;

VertexSource::VertexSource(SlotData &slot, VertexAttachment &attachment)
	: _slot(slot), _attachment(&attachment), _weight1(0), _weight2(0), _ia(0), _ib(0), _ic(0), _id(0) {
	_vertices.setSize(3, 0);
	_reference.setSize(4, 0);
	for (int i = 0; i < 9; i++) _offsets[i] = 0;
}

VertexSource::~VertexSource() {
}

bool VertexSource::worldTransform(Skeleton &skeleton, Slot &slot, BonePose &out, float *world) {
	Attachment *applied = slot.getAppliedPose().getAttachment();
	if (!matches(applied)) return false;
	VertexAttachment *attachment = static_cast<VertexAttachment *>(applied);
	BonePose &slotBone = slot.getBone().getAppliedPose();
	slotBone.validateWorldTransform(skeleton);
	Array<float> &deformArray = deform(slot, *attachment);
	vertex(skeleton, *attachment, slotBone, deformArray, 0, world);
	vertex(skeleton, *attachment, slotBone, deformArray, 1, world);
	vertex(skeleton, *attachment, slotBone, deformArray, 2, world);
	float x1 = world[0], y1 = world[1], x2 = world[2], y2 = world[3], x3 = world[4], y3 = world[5];
	float e1x = x2 - x1, e1y = y2 - y1, e2x = x3 - x1, e2y = y3 - y1;
	out._a = e1x * _ia + e2x * _ic;
	out._b = e1x * _ib + e2x * _id;
	out._c = e1y * _ia + e2y * _ic;
	out._d = e1y * _ib + e2y * _id;
	float weight3 = 1 - _weight1 - _weight2;
	out._worldX = x1 * _weight1 + x2 * _weight2 + x3 * weight3;
	out._worldY = y1 * _weight1 + y2 * _weight2 + y3 * weight3;
	return true;
}

void VertexSource::vertex(Skeleton &skeleton, VertexAttachment &attachment, BonePose &slotBone, Array<float> &deformArray, int i, float *world) {
	int o = i * 3, b = _offsets[o], v = _offsets[o + 1], w = i << 1;
	float *vertices = attachment.getVertices().buffer();
	if (b == -1) {
		float *source = deformArray.size() > 0 ? deformArray.buffer() : vertices;// Deform is absolute.
		float x = source[v], y = source[v + 1];
		world[w] = x * slotBone._a + y * slotBone._b + slotBone._worldX;
		world[w + 1] = x * slotBone._c + y * slotBone._d + slotBone._worldY;
		return;
	}
	Array<Bone *> &skeletonBones = skeleton.getBones();
	Array<int> &bones = attachment.getBones();
	float *deform = deformArray.size() > 0 ? deformArray.buffer() : NULL;
	float wx = 0, wy = 0;
	int n = bones[b++];
	for (int f = _offsets[o + 2], end = b + n; b < end; b++, v += 3, f += 2) {
		BonePose &bone = skeletonBones[bones[b]]->getAppliedPose();
		bone.validateWorldTransform(skeleton);
		float vx = vertices[v], vy = vertices[v + 1], weight = vertices[v + 2];
		if (deform != NULL) {
			vx += deform[f];
			vy += deform[f + 1];
		}
		wx += (vx * bone._a + vy * bone._b + bone._worldX) * weight;
		wy += (vx * bone._c + vy * bone._d + bone._worldY) * weight;
	}
	world[w] = wx;
	world[w + 1] = wy;
}

Array<float> &VertexSource::deform(Slot &slot, VertexAttachment &attachment) {
	SP_UNUSED(attachment);
	return slot.getAppliedPose().getDeform();
}

bool VertexSource::matches(Attachment *attachment) {
	if (attachment == _attachment) return true;
	if (attachment == NULL) return false;
	if (attachment->getRTTI().instanceOf(MeshAttachment::rtti)) return static_cast<MeshAttachment *>(attachment)->getSourceMesh() == _attachment;
	if (attachment->getRTTI().instanceOf(ShapeAttachment::rtti)) return static_cast<ShapeAttachment *>(attachment)->getSourceShape() == _attachment;
	return false;
}

void VertexSource::update() {
	VertexAttachment &attachment = *_attachment;
	int unweighted = (int) attachment.getUnweightedVertexCount() >> 1, count = (int) attachment.getWorldVerticesLength() >> 1;
	Array<int> &bones = attachment.getBones();
	for (int i = 0, o = 0; i < 3; i++, o += 3) {
		int vertex = _vertices[i];
		if (vertex < 0 || vertex >= count) {
			// The reference runtime throws for an invalid vertex.
			_offsets[o] = -1;
			_offsets[o + 1] = 0;
			continue;
		}
		if (vertex < unweighted) {
			_offsets[o] = -1;
			_offsets[o + 1] = vertex << 1;
			continue;
		}
		int b = 0, v = unweighted << 1, f = v;
		for (int n = vertex - unweighted; n > 0; n--) {
			int influences = bones[b];
			b += influences + 1;
			v += influences * 3;
			f += influences << 1;
		}
		_offsets[o] = b;
		_offsets[o + 1] = v;
		_offsets[o + 2] = f;
	}
}

SlotData &VertexSource::getSlot() {
	return _slot;
}

VertexAttachment &VertexSource::getAttachment() {
	return *_attachment;
}

void VertexSource::setAttachment(VertexAttachment &attachment) {
	_attachment = &attachment;
}

Array<int> &VertexSource::getVertices() {
	return _vertices;
}

float VertexSource::getWeight1() {
	return _weight1;
}

float VertexSource::getWeight2() {
	return _weight2;
}

void VertexSource::setWeights(float weight1, float weight2) {
	_weight1 = weight1;
	_weight2 = weight2;
}

Array<float> &VertexSource::getReference() {
	return _reference;
}

void VertexSource::setReference(float x1, float y1, float x2, float y2) {
	_reference[0] = x1;
	_reference[1] = y1;
	_reference[2] = x2;
	_reference[3] = y2;
	float det = 1 / (x1 * y2 - x2 * y1);
	_ia = y2 * det;
	_ib = -x2 * det;
	_ic = -y1 * det;
	_id = x1 * det;
}
