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

import type { Slot } from "../Slot.js";
import type { SlotPose } from "../SlotPose.js";
import type { TextureRegion } from "../Texture.js";
import { TextureAtlasRegion } from "../TextureAtlas.js";
import { Color, MathUtils, type NumberArrayLike } from "../Utils.js";
import { Attachment } from "./Attachment.js";
import type { HasSequence } from "./HasSequence.js";
import type { Sequence } from "./Sequence.js";

/** An attachment that displays a textured quadrilateral.
 *
 * See [Region attachments](http://esotericsoftware.com/spine-regions) in the Spine User Guide. */
export class RegionAttachment extends Attachment implements HasSequence {
	static readonly BLX = 0; static readonly BLY = 1;
	static readonly ULX = 2; static readonly ULY = 3;
	static readonly URX = 4; static readonly URY = 5;
	static readonly BRX = 6; static readonly BRY = 7;
	/** The triangle indices of the world vertices, in {@link computeWorldVertices} order. */
	static readonly QUAD_TRIANGLES = [0, 1, 2, 2, 3, 0];

	readonly sequence: Sequence;

	/** The local x translation. */
	x = 0;

	/** The local y translation. */
	y = 0;

	/** The local scaleX. */
	scaleX = 1;

	/** The local scaleY. */
	scaleY = 1;

	/** The local rotation in degrees, counterclockwise. */
	rotation = 0;

	/** The width of the region attachment in Spine. */
	width = 0;

	/** The height of the region attachment in Spine. */
	height = 0;

	/** The name of the texture region for this attachment. */
	path?: string;

	/** The color to tint the region attachment. */
	color = new Color(1, 1, 1, 1);

	tempColor = new Color(1, 1, 1, 1);

	constructor (name: string, sequence: Sequence) {
		super(name);
		if (sequence == null) throw new Error("sequence cannot be null.");
		this.sequence = sequence;
	}

	/** Returns a copy of this attachment. */
	copy (): Attachment {
		const copy = new RegionAttachment(this.name, this.sequence.copy());
		this.copyAttachmentTo(copy);
		copy.path = this.path;
		copy.x = this.x;
		copy.y = this.y;
		copy.scaleX = this.scaleX;
		copy.scaleY = this.scaleY;
		copy.rotation = this.rotation;
		copy.width = this.width;
		copy.height = this.height;
		copy.color.setFromColor(this.color);
		return copy;
	}

	/** Transforms the attachment's four vertices to world coordinates.
	 *
	 * See [World transforms](https://esotericsoftware.com/spine-runtime-skeletons#World-transforms) in the Spine Runtimes Guide.
	 * @param vertexOffsets The vertex {@link Sequence.getOffsets | offsets}.
	 * @param worldVertices The output world vertices. Must have a length >= `offset` + 8.
	 * @param offset The `worldVertices` index to begin writing values. */
	computeWorldVertices (slot: Slot, vertexOffsets: NumberArrayLike, worldVertices: NumberArrayLike, offset: number) {
		const bone = slot.bone.appliedPose;
		const x = bone.worldX, y = bone.worldY;
		const a = bone.a, b = bone.b, c = bone.c, d = bone.d;

		let offsetX = vertexOffsets[RegionAttachment.BRX];
		let offsetY = vertexOffsets[RegionAttachment.BRY];
		worldVertices[offset] = offsetX * a + offsetY * b + x; // br
		worldVertices[offset + 1] = offsetX * c + offsetY * d + y;

		offsetX = vertexOffsets[RegionAttachment.BLX];
		offsetY = vertexOffsets[RegionAttachment.BLY];
		worldVertices[offset + 2] = offsetX * a + offsetY * b + x; // bl
		worldVertices[offset + 3] = offsetX * c + offsetY * d + y;

		offsetX = vertexOffsets[RegionAttachment.ULX];
		offsetY = vertexOffsets[RegionAttachment.ULY];
		worldVertices[offset + 4] = offsetX * a + offsetY * b + x; // ul
		worldVertices[offset + 5] = offsetX * c + offsetY * d + y;

		offsetX = vertexOffsets[RegionAttachment.URX];
		offsetY = vertexOffsets[RegionAttachment.URY];
		worldVertices[offset + 6] = offsetX * a + offsetY * b + x; // ur
		worldVertices[offset + 7] = offsetX * c + offsetY * d + y;
	}

	/** Returns the vertex {@link Sequence.getOffsets | offsets} for the specified slot pose. */
	getOffsets (pose: SlotPose): NumberArrayLike {
		return this.sequence.getOffsets(this.sequence.resolveIndex(pose));
	}

	updateSequence () {
		this.sequence.update(this);
	}

	/** Computes {@link Sequence.getUVs | UVs} and {@link Sequence.getOffsets | offsets} for a region attachment.
	 * @param uvs Output array for the computed UVs, length of 8.
	 * @param offset Output array for the computed vertex offsets, length of 8. */
	static computeUVs (region: TextureRegion | null, x: number, y: number, scaleX: number, scaleY: number, rotation: number, width: number,
		height: number, offset: NumberArrayLike, uvs: NumberArrayLike): void {
		let localX2 = width / 2, localY2 = height / 2;
		let localX = -localX2, localY = -localY2;
		let rotated = false;
		if (region instanceof TextureAtlasRegion) {
			// The atlas bounds are the unrotated size: the packed size on the texture swaps them when rotated 90 degrees.
			const rotate = region.degrees === 90;
			const packedWidth = rotate ? region.height : region.width, packedHeight = rotate ? region.width : region.height;
			localX += region.offsetX / region.originalWidth * width;
			localY += region.offsetY / region.originalHeight * height;
			if (rotate) {
				rotated = true;
				localX2 -= (region.originalWidth - region.offsetX - packedHeight) / region.originalWidth * width;
				localY2 -= (region.originalHeight - region.offsetY - packedWidth) / region.originalHeight * height;
			} else {
				localX2 -= (region.originalWidth - region.offsetX - packedWidth) / region.originalWidth * width;
				localY2 -= (region.originalHeight - region.offsetY - packedHeight) / region.originalHeight * height;
			}
		}
		localX *= scaleX;
		localY *= scaleY;
		localX2 *= scaleX;
		localY2 *= scaleY;
		const r = rotation * MathUtils.degRad, cos = Math.cos(r), sin = Math.sin(r);
		const localXCos = localX * cos + x;
		const localXSin = localX * sin;
		const localYCos = localY * cos + y;
		const localYSin = localY * sin;
		const localX2Cos = localX2 * cos + x;
		const localX2Sin = localX2 * sin;
		const localY2Cos = localY2 * cos + y;
		const localY2Sin = localY2 * sin;
		offset[RegionAttachment.BLX] = localXCos - localYSin;
		offset[RegionAttachment.BLY] = localYCos + localXSin;
		offset[RegionAttachment.ULX] = localXCos - localY2Sin;
		offset[RegionAttachment.ULY] = localY2Cos + localXSin;
		offset[RegionAttachment.URX] = localX2Cos - localY2Sin;
		offset[RegionAttachment.URY] = localY2Cos + localX2Sin;
		offset[RegionAttachment.BRX] = localX2Cos - localYSin;
		offset[RegionAttachment.BRY] = localYCos + localX2Sin;
		if (region == null) {
			uvs[RegionAttachment.BLX] = 0;
			uvs[RegionAttachment.BLY] = 0;
			uvs[RegionAttachment.ULX] = 0;
			uvs[RegionAttachment.ULY] = 1;
			uvs[RegionAttachment.URX] = 1;
			uvs[RegionAttachment.URY] = 1;
			uvs[RegionAttachment.BRX] = 1;
			uvs[RegionAttachment.BRY] = 0;
		} else {
			uvs[RegionAttachment.BLX] = region.u2;
			uvs[RegionAttachment.ULY] = region.v2;
			uvs[RegionAttachment.URX] = region.u;
			uvs[RegionAttachment.BRY] = region.v;
			if (rotated) {
				uvs[RegionAttachment.BLY] = region.v;
				uvs[RegionAttachment.ULX] = region.u2;
				uvs[RegionAttachment.URY] = region.v2;
				uvs[RegionAttachment.BRX] = region.u;
			} else {
				uvs[RegionAttachment.BLY] = region.v2;
				uvs[RegionAttachment.ULX] = region.u;
				uvs[RegionAttachment.URY] = region.v;
				uvs[RegionAttachment.BRX] = region.u2;
			}
		}
	}

	static X1 = 0;
	static Y1 = 1;
	static C1R = 2;
	static C1G = 3;
	static C1B = 4;
	static C1A = 5;
	static U1 = 6;
	static V1 = 7;

	static X2 = 8;
	static Y2 = 9;
	static C2R = 10;
	static C2G = 11;
	static C2B = 12;
	static C2A = 13;
	static U2 = 14;
	static V2 = 15;

	static X3 = 16;
	static Y3 = 17;
	static C3R = 18;
	static C3G = 19;
	static C3B = 20;
	static C3A = 21;
	static U3 = 22;
	static V3 = 23;

	static X4 = 24;
	static Y4 = 25;
	static C4R = 26;
	static C4G = 27;
	static C4B = 28;
	static C4A = 29;
	static U4 = 30;
	static V4 = 31;
}
