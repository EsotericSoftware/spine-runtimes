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

import { Buffer, BufferUsage, Geometry } from 'pixi.js';

const placeHolderBufferData = new Float32Array(1);
const placeHolderIndexData = new Uint32Array(1);

export class DarkTintBatchGeometry extends Geometry {
	constructor () {
		const vertexSize = 7;

		const attributeBuffer = new Buffer({
			data: placeHolderBufferData,
			label: 'attribute-batch-buffer',
			usage: BufferUsage.VERTEX | BufferUsage.COPY_DST,
			shrinkToFit: false,
		});

		const indexBuffer = new Buffer({
			data: placeHolderIndexData,
			label: 'index-batch-buffer',
			usage: BufferUsage.INDEX | BufferUsage.COPY_DST, // | BufferUsage.STATIC,
			shrinkToFit: false,
		});

		const stride = vertexSize * 4;

		super({
			attributes: {
				aPosition: {
					buffer: attributeBuffer,
					format: 'float32x2',
					stride,
					offset: 0,
				},
				aUV: {
					buffer: attributeBuffer,
					format: 'float32x2',
					stride,
					offset: 2 * 4,
				},
				aColor: {
					buffer: attributeBuffer,
					format: 'unorm8x4',
					stride,
					offset: 4 * 4,
				},
				aDarkColor: {
					buffer: attributeBuffer,
					format: 'unorm8x4',
					stride,
					offset: 5 * 4,
				},
				aTextureIdAndRound: {
					buffer: attributeBuffer,
					format: 'uint16x2',
					stride,
					offset: 6 * 4,
				},
			},
			indexBuffer
		});
	}
}
