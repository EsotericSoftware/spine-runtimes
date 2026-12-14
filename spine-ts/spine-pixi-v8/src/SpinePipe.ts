/******************************************************************************
 * Spine Runtimes License Agreement
 * Last updated April 5, 2025. Replaces all prior versions.
 *
 * Copyright (c) 2013-2025, Esoteric Software LLC
 *
 * Integration of the Spine Runtimes into software or otherwise creating
 * derivative works of the Spine Runtimes is permitted under the terms and
 * conditions of Section 2 of the Spine Editor License Agreement:
 * http://esotericsoftware.com/spine-editor-license
 *
 * Otherwise, it is permitted to integrate the Spine Runtimes into software
 * or otherwise create derivative works of the Spine Runtimes (collectively,
 * "Products"), provided that each user of the Products must obtain their own
 * Spine Editor license and redistribution of the Products in any form must
 * include this license and copyright notice.
 *
 * THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
 * BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THE SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************/

import { SkeletonRenderer as CanvasSkeletonRenderer, MeshAttachment, RegionAttachment } from '@esotericsoftware/spine-canvas';
import {
	type BLEND_MODES,
	type CanvasRenderer,
	type Container, ExtensionType,
	extensions,
	type InstructionSet,
	type Renderer,
	RendererType,
	type RenderPipe,
} from 'pixi.js';
import { BatchableSpineSlot } from './BatchableSpineSlot.js';
import type { Spine } from './Spine.js';

const spineBlendModeMap: Record<number, BLEND_MODES> = {
	0: 'normal',
	1: 'add',
	2: 'multiply',
	3: 'screen'
};

type GpuSpineDataElement = { slotBatches: Record<string, BatchableSpineSlot | undefined> };

// eslint-disable-next-line max-len
export class SpinePipe implements RenderPipe<Spine> {
	/** @ignore */
	static extension = {
		type: [
			ExtensionType.WebGLPipes,
			ExtensionType.WebGPUPipes,
			ExtensionType.CanvasPipes,
		],
		name: 'spine',
	} as const;

	renderer: Renderer;
	private canvasSkeletonRenderer!: CanvasSkeletonRenderer;

	private gpuSpineData: Record<string, GpuSpineDataElement> = {};
	private readonly _destroyRenderableBound = this.destroyRenderable.bind(this) as (renderable: Container) => void;

	constructor (renderer: Renderer) {
		this.renderer = renderer;
	}

	validateRenderable (spine: Spine): boolean {
		if (this.renderer.type === RendererType.CANVAS) {
			return true;
		}

		spine._validateAndTransformAttachments();

		// if spine attachments have changed or destroyed, we need to rebuild the batch!
		if (spine.spineAttachmentsDirty) {
			return true;
		}

		// if the textures have changed, we need to rebuild the batch, but only if the texture is not already in the batch
		else if (spine.spineTexturesDirty) {
			// loop through and see if the textures have changed..
			const drawOrder = spine.skeleton.drawOrder.appliedPose;
			const gpuSpine = this.gpuSpineData[spine.uid];

			if (!gpuSpine) return false;

			for (let i = 0, n = drawOrder.length; i < n; i++) {
				const slot = drawOrder[i];
				if (!slot.bone.active) continue;

				const attachment = slot.appliedPose.attachment;

				if (attachment instanceof RegionAttachment || attachment instanceof MeshAttachment) {
					const cacheData = spine._getCachedData(slot, attachment);
					const batchableSpineSlot = gpuSpine.slotBatches[cacheData.id];

					const texture = cacheData.texture;

					if (texture !== batchableSpineSlot?.texture) {
						if (!batchableSpineSlot?._batcher.checkAndUpdateTexture(batchableSpineSlot, texture)) {
							return true;
						}
					}
				}
			}
		}

		return false;
	}

	execute (spine: Spine) {
		if (this.renderer.type === RendererType.CANVAS) {
			const renderer = this.renderer as CanvasRenderer;
			const groupAlpha = ((spine.groupColorAlpha >>> 24) & 0xFF) / 255;
			const contextSystem = renderer.canvasContext;
			const context = contextSystem.activeContext;

			context.save();

			if (!this.canvasSkeletonRenderer) {
				this.canvasSkeletonRenderer = new CanvasSkeletonRenderer(context as unknown as CanvasRenderingContext2D);
				this.canvasSkeletonRenderer.triangleRendering = true;
			}

			contextSystem.setContextTransform(spine.groupTransform, (renderer._roundPixels | spine._roundPixels) === 1);

			const oldAlpha = spine.skeleton.color.a;
			spine.skeleton.color.a *= groupAlpha;
			this.canvasSkeletonRenderer.draw(spine.skeleton);
			spine.skeleton.color.a = oldAlpha;

			context.restore();
		}
	}

	addRenderable (spine: Spine, instructionSet: InstructionSet) {
		if (this.renderer.type === RendererType.CANVAS) {
			this.renderer.renderPipes.batch.break(instructionSet);
			instructionSet.add(spine);
			return;
		}

		const gpuSpine = this._getSpineData(spine);

		const batcher = this.renderer.renderPipes.batch;

		const drawOrder = spine.skeleton.drawOrder.appliedPose;

		const roundPixels = (this.renderer._roundPixels | spine._roundPixels) as 0 | 1;

		spine._validateAndTransformAttachments();

		spine.spineAttachmentsDirty = false;
		spine.spineTexturesDirty = false;

		for (let i = 0, n = drawOrder.length; i < n; i++) {
			const slot = drawOrder[i];
			if (!slot.bone.active) continue;

			const attachment = slot.appliedPose.attachment;
			const blendMode = spineBlendModeMap[slot.data.blendMode];
			let skipRender = false;

			if (attachment instanceof RegionAttachment || attachment instanceof MeshAttachment) {
				const cacheData = spine._getCachedData(slot, attachment);
				const batchableSpineSlot = gpuSpine.slotBatches[cacheData.id] ||= new BatchableSpineSlot();

				batchableSpineSlot.setData(
					spine,
					cacheData,
					blendMode,
					roundPixels
				);

				skipRender = cacheData.skipRender;
				if (!skipRender) {
					batcher.addToBatch(batchableSpineSlot, instructionSet);
				}
			}

			const containerAttachment = spine._slotsObject[slot.data.name];

			if (containerAttachment?.wasRenderable) {
				const container = containerAttachment.container;

				container.includeInBuild = true;
				// See https://github.com/pixijs/pixijs/blob/b4c050a791fe65e979e467c9cba2bda0c01a1c35/src/scene/container/utils/collectAllRenderables.ts#L28
				// biome-ignore lint/style/noNonNullAssertion: it was in pixi code
				container.collectRenderables(instructionSet, this.renderer, null!);

				container.includeInBuild = false;
			}
		}
	}

	updateRenderable (spine: Spine) {
		const gpuSpine = this.gpuSpineData[spine.uid];

		if (!gpuSpine) return;

		// Pixi can call updateRenderable without a preceding validateRenderable in the same frame (for example,
		// when a parent's transform or alpha changes). If the batch must be rebuilt, request the rebuild instead of
		// writing into attribute buffer ranges that may now belong to other elements.
		if (this.validateRenderable(spine)) {
			const renderGroup = spine.renderGroup || spine.parentRenderGroup;
			if (renderGroup) renderGroup.structureDidChange = true;
			return;
		}

		spine.spineAttachmentsDirty = false;
		spine.spineTexturesDirty = false;

		const drawOrder = spine.skeleton.drawOrder.appliedPose;

		for (let i = 0, n = drawOrder.length; i < n; i++) {
			const slot = drawOrder[i];
			if (!slot.bone.active) continue;

			const attachment = slot.appliedPose.attachment;

			if (attachment instanceof RegionAttachment || attachment instanceof MeshAttachment) {
				const cacheData = spine._getCachedData(slot, attachment);

				if (!cacheData.skipRender) {
					const batchableSpineSlot = gpuSpine.slotBatches[cacheData.id];
					if (batchableSpineSlot) {
						// biome-ignore lint/style/noNonNullAssertion: if clipped is true, clippedData exists
						batchableSpineSlot.uvs = cacheData.clipped ? cacheData.clippedData!.uvs : cacheData.uvs;
						batchableSpineSlot._batcher?.updateElement(batchableSpineSlot);
					}
				}
			}
		}
	}

	destroyRenderable (spine: Spine) {
		delete this.gpuSpineData[spine.uid];
		spine.off('destroyed', this._destroyRenderableBound);
	}

	destroy () {
		(this.gpuSpineData as unknown) = null;
		(this.renderer as unknown) = null;
		(this.canvasSkeletonRenderer as unknown) = null;
	}

	private _getSpineData (spine: Spine): GpuSpineDataElement {
		return this.gpuSpineData[spine.uid] || this._initMeshData(spine);
	}

	private _initMeshData (spine: Spine): GpuSpineDataElement {
		this.gpuSpineData[spine.uid] = { slotBatches: {} };
		spine.on('destroyed', this._destroyRenderableBound);
		return this.gpuSpineData[spine.uid];
	}
}

extensions.add(SpinePipe);
