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

#include <spine/SkeletonRenderer.h>
#include <spine/Skeleton.h>
#include <spine/Slot.h>
#include <spine/SlotData.h>
#include <spine/RegionAttachment.h>
#include <spine/MeshAttachment.h>
#include <spine/ClippingAttachment.h>
#include <spine/Bone.h>

using namespace spine;

SkeletonRenderer::SkeletonRenderer() : _allocator(4096), _worldVertices(), _quadIndices(), _clipping(), _renderCommands() {
	_quadIndices.add(0);
	_quadIndices.add(1);
	_quadIndices.add(2);
	_quadIndices.add(2);
	_quadIndices.add(3);
	_quadIndices.add(0);
}

SkeletonRenderer::~SkeletonRenderer() {
}

/// The blend mode to draw the slot's attachment with, without combined groups, or BlendMode_Hidden to not draw it, like the
/// reference renderer: a hidden slot (Slot::isHidden()) isn't drawn, a special mode uses the fallback, and additive with a blend
/// amount that rounds to 0 of 255 draws as normal.
static BlendMode drawBlendMode(Slot &slot) {
	if (slot.isHidden()) return BlendMode_Hidden;
	SlotPose &pose = slot.getAppliedPose();
	BlendMode blendMode = pose.getBlendMode();
	if (BlendMode_isSpecial(blendMode)) return pose.getBlendFallback();
	if (blendMode == BlendMode_Additive && !(pose.getBlendAmount() * 255 + 0.5f >= 1)) return BlendMode_Normal;
	return blendMode;
}

static RenderCommand *createRenderCommand(BlockAllocator &allocator, int numVertices, int32_t numIndices, BlendMode blendMode, void *texture) {
	RenderCommand *cmd = allocator.allocate<RenderCommand>(1);
	cmd->positions = allocator.allocate<float>(numVertices << 1);
	cmd->uvs = allocator.allocate<float>(numVertices << 1);
	cmd->colors = allocator.allocate<uint32_t>(numVertices);
	cmd->darkColors = allocator.allocate<uint32_t>(numVertices);
	cmd->numVertices = numVertices;
	cmd->indices = allocator.allocate<uint16_t>(numIndices);
	cmd->numIndices = numIndices;
	cmd->blendMode = blendMode;
	cmd->texture = texture;
	cmd->next = nullptr;
	return cmd;
}

static RenderCommand *batchSubCommands(BlockAllocator &allocator, Array<RenderCommand *> &commands, int first, int last, int numVertices,
									   int numIndices) {
	RenderCommand *batched = createRenderCommand(allocator, numVertices, numIndices, commands[first]->blendMode, commands[first]->texture);
	float *positions = batched->positions;
	float *uvs = batched->uvs;
	uint32_t *colors = batched->colors;
	uint32_t *darkColors = batched->darkColors;
	uint16_t *indices = batched->indices;
	int indicesOffset = 0;
	for (int i = first; i <= last; i++) {
		RenderCommand *cmd = commands[i];
		memcpy(positions, cmd->positions, sizeof(float) * 2 * cmd->numVertices);
		memcpy(uvs, cmd->uvs, sizeof(float) * 2 * cmd->numVertices);
		memcpy(colors, cmd->colors, sizeof(int32_t) * cmd->numVertices);
		memcpy(darkColors, cmd->darkColors, sizeof(int32_t) * cmd->numVertices);
		for (int ii = 0; ii < cmd->numIndices; ii++) indices[ii] = cmd->indices[ii] + indicesOffset;
		indicesOffset += cmd->numVertices;
		positions += 2 * cmd->numVertices;
		uvs += 2 * cmd->numVertices;
		colors += cmd->numVertices;
		darkColors += cmd->numVertices;
		indices += cmd->numIndices;
	}
	return batched;
}

static RenderCommand *batchCommands(BlockAllocator &allocator, Array<RenderCommand *> &commands) {
	if (commands.size() == 0) return nullptr;

	RenderCommand *root = nullptr;
	RenderCommand *last = nullptr;

	RenderCommand *first = commands[0];
	int startIndex = 0;
	int i = 1;
	int numVertices = first->numVertices;
	int numIndices = first->numIndices;
	while (i <= (int) commands.size()) {
		RenderCommand *cmd = i < (int) commands.size() ? commands[i] : nullptr;

		if (cmd && cmd->numVertices == 0 && cmd->numIndices == 0) {
			i++;
			continue;
		}

		if (cmd != nullptr && cmd->texture == first->texture && cmd->blendMode == first->blendMode && cmd->colors[0] == first->colors[0] &&
			cmd->darkColors[0] == first->darkColors[0] && numIndices + cmd->numIndices < 0xffff) {
			numVertices += cmd->numVertices;
			numIndices += cmd->numIndices;
		} else {
			RenderCommand *batched = batchSubCommands(allocator, commands, startIndex, i - 1, numVertices, numIndices);
			if (!last) {
				root = last = batched;
			} else {
				last->next = batched;
				last = batched;
			}
			if (i == (int) commands.size()) break;
			first = commands[i];
			startIndex = i;
			numVertices = first->numVertices;
			numIndices = first->numIndices;
		}
		i++;
	}
	return root;
}

RenderCommand *SkeletonRenderer::render(Skeleton &skeleton) {
	_allocator.compress();
	_renderCommands.clear();

	SkeletonClipping &clipper = _clipping;

	Array<Slot *> &drawOrder = skeleton.getDrawOrder().getAppliedPose();
	for (unsigned i = 0; i < drawOrder.size(); ++i) {
		Slot &slot = *drawOrder[i];
		Attachment *attachment = slot.getAppliedPose().getAttachment();
		if (!attachment) {
			clipper.clipEnd(slot);
			continue;
		}

		// Early out if the slot color is 0, the bone is not active, or the slot isn't drawn (a hidden slot or fallback draws
		// nothing, but its clipping attachment still applies).
		BlendMode blendMode = drawBlendMode(slot);
		if ((slot.getAppliedPose().getColor().a == 0 || !slot.getBone().isActive() || blendMode == BlendMode_Hidden) &&
			!attachment->getRTTI().isExactly(ClippingAttachment::rtti)) {
			clipper.clipEnd(slot);
			continue;
		}

		Array<float> *worldVertices = &_worldVertices;
		Array<unsigned short> *quadIndices = &_quadIndices;
		Array<float> *vertices = worldVertices;
		int32_t verticesCount;
		Array<float> *uvs;
		Array<unsigned short> *indices;
		int32_t indicesCount;
		Color *attachmentColor;
		void *texture;

		if (attachment->getRTTI().isExactly(RegionAttachment::rtti)) {
			RegionAttachment *regionAttachment = (RegionAttachment *) attachment;
			attachmentColor = &regionAttachment->getColor();

			if (attachmentColor->a == 0) {
				clipper.clipEnd(slot);
				continue;
			}

			Sequence &sequence = regionAttachment->getSequence();
			int sequenceIndex = sequence.resolveIndex(slot.getAppliedPose());
			TextureRegion *region = sequence.getRegion(sequenceIndex);
			if (!region) {// Loaded with missing regions allowed.
				clipper.clipEnd(slot);
				continue;
			}
			worldVertices->setSize(8, 0);
			regionAttachment->computeWorldVertices(slot, regionAttachment->getOffsets(slot.getAppliedPose()), *worldVertices, 0, 2);
			verticesCount = 4;
			uvs = &sequence.getUVs(sequenceIndex);
			indices = quadIndices;
			indicesCount = 6;
			texture = region->_rendererObject;

		} else if (attachment->getRTTI().isExactly(MeshAttachment::rtti)) {
			MeshAttachment *mesh = (MeshAttachment *) attachment;
			attachmentColor = &mesh->getColor();

			if (attachmentColor->a == 0) {
				clipper.clipEnd(slot);
				continue;
			}

			Sequence &sequence = mesh->getSequence();
			int sequenceIndex = sequence.resolveIndex(slot.getAppliedPose());
			TextureRegion *region = sequence.getRegion(sequenceIndex);
			if (!region) {// Loaded with missing regions allowed.
				clipper.clipEnd(slot);
				continue;
			}
			worldVertices->setSize(mesh->getWorldVerticesLength(), 0);
			mesh->computeWorldVertices(skeleton, slot, 0, mesh->getWorldVerticesLength(), worldVertices->buffer(), 0, 2);
			verticesCount = (int32_t) (mesh->getWorldVerticesLength() >> 1);
			uvs = &sequence.getUVs(sequenceIndex);
			indices = &mesh->getTriangles();
			indicesCount = (int32_t) indices->size();
			texture = region->_rendererObject;

		} else if (attachment->getRTTI().isExactly(ClippingAttachment::rtti)) {
			ClippingAttachment *clip = (ClippingAttachment *) slot.getAppliedPose().getAttachment();
			clipper.clipStart(skeleton, slot, clip);
			continue;
		} else {
			// TODO(render): shape and scissor attachments are drawn by the new renderer.
			clipper.clipEnd(slot);
			continue;
		}

		uint8_t r = static_cast<uint8_t>(skeleton.getColor().r * slot.getAppliedPose().getColor().r * attachmentColor->r * 255);
		uint8_t g = static_cast<uint8_t>(skeleton.getColor().g * slot.getAppliedPose().getColor().g * attachmentColor->g * 255);
		uint8_t b = static_cast<uint8_t>(skeleton.getColor().b * slot.getAppliedPose().getColor().b * attachmentColor->b * 255);
		uint8_t a = static_cast<uint8_t>(skeleton.getColor().a * slot.getAppliedPose().getColor().a * attachmentColor->a * 255);
		uint32_t color = (a << 24) | (r << 16) | (g << 8) | b;
		uint32_t darkColor = 0xff000000;
		if (slot.getAppliedPose().hasDarkColor()) {
			Color &slotDarkColor = slot.getAppliedPose().getDarkColor();
			darkColor = 0xff000000 | (static_cast<uint8_t>(slotDarkColor.r * 255) << 16) | (static_cast<uint8_t>(slotDarkColor.g * 255) << 8) |
				static_cast<uint8_t>(slotDarkColor.b * 255);
		}

		if (clipper.isClipping()) {
			clipper.clipTriangles(*worldVertices, *indices, *uvs, 2);
			vertices = &clipper.getClippedVertices();
			verticesCount = (int32_t) (clipper.getClippedVertices().size() >> 1);
			uvs = &clipper.getClippedUVs();
			indices = &clipper.getClippedTriangles();
			indicesCount = (int32_t) (clipper.getClippedTriangles().size());
		}

		if (verticesCount == 0 || indicesCount == 0) {// Clipped away.
			clipper.clipEnd(slot);
			continue;
		}

		RenderCommand *cmd = createRenderCommand(_allocator, verticesCount, indicesCount, blendMode, texture);
		_renderCommands.add(cmd);
		memcpy(cmd->positions, vertices->buffer(), (verticesCount << 1) * sizeof(float));
		memcpy(cmd->uvs, uvs->buffer(), (verticesCount << 1) * sizeof(float));
		for (int ii = 0; ii < verticesCount; ii++) {
			cmd->colors[ii] = color;
			cmd->darkColors[ii] = darkColor;
		}
		memcpy(cmd->indices, indices->buffer(), indices->size() * sizeof(uint16_t));
		clipper.clipEnd(slot);
	}
	clipper.clipEnd();

	return batchCommands(_allocator, _renderCommands);
}
