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

import type { TextureRegion } from "../Texture.js";
import { TextureAtlasRegion } from "../TextureAtlas.js";
import { Color, type NumberArrayLike, Utils } from "../Utils.js";
import type { HasSequence } from "./HasSequence.js";
import type { Sequence } from "./Sequence.js";
import { VertexAttachment } from "./VertexAttachment.js";

/** An attachment that displays a textured mesh. A mesh has hull vertices and internal vertices within the hull. Holes are not
 * supported. Each vertex has UVs (texture coordinates) and triangles that are used to map an image on to the mesh.
 *
 * See [Mesh attachments](http://esotericsoftware.com/spine-meshes) in the Spine User Guide. */
export class MeshAttachment extends VertexAttachment implements HasSequence {
	readonly sequence: Sequence;

	/** The UV pair for each vertex, normalized within the texture region. */
	regionUVs: NumberArrayLike = [];

	/** Triplets of vertex indices which describe the mesh's triangulation. */
	triangles: Array<number> = [];

	/** The number of entries at the beginning of {@link vertices} that make up the mesh hull. */
	hullLength: number = 0;

	/** The name of the texture region for this attachment. */
	path?: string;

	/** The color to tint the mesh. */
	color = new Color(1, 1, 1, 1);

	private sourceMesh: MeshAttachment | null = null;

	// Nonessential.

	/** Vertex index pairs describing edges for controlling triangulation, or null if nonessential data was not exported. Mesh
	 * triangles do not cross edges. Triangulation is not performed at runtime. */
	edges: Array<number> | null = null;

	/** The width of the mesh's image, or zero if nonessential data was not exported. */
	width: number = 0;

	/** The height of the mesh's image, or zero if nonessential data was not exported. */
	height: number = 0;

	tempColor = new Color(0, 0, 0, 0);

	constructor (name: string, sequence: Sequence) {
		super(name);
		if (sequence == null) throw new Error("sequence cannot be null.");
		this.sequence = sequence;
	}

	copy (): MeshAttachment {
		if (this.sourceMesh) return this.newLinkedMesh();

		const copy = new MeshAttachment(this.name, this.sequence.copy());
		this.copyTo(copy);

		copy.path = this.path;
		copy.color.setFromColor(this.color);
		copy.regionUVs = Utils.newFloatArray(this.regionUVs.length);
		Utils.arrayCopy(this.regionUVs, 0, copy.regionUVs, 0, this.regionUVs.length);
		copy.triangles = [];
		Utils.arrayCopy(this.triangles, 0, copy.triangles, 0, this.triangles.length);
		copy.hullLength = this.hullLength;

		// Nonessential.
		if (this.edges) {
			copy.edges = [];
			Utils.arrayCopy(this.edges, 0, copy.edges, 0, this.edges.length);
		}
		copy.width = this.width;
		copy.height = this.height;

		return copy;
	}

	updateSequence () {
		this.sequence.update(this);
	}

	/** The source mesh if this is a linked mesh, else null. A linked mesh shares the {@link bones}, {@link vertices},
	 * {@link weightedVertexCount}, {@link regionUVs}, {@link triangles}, {@link hullLength}, {@link edges}, {@link width},
	 * and {@link height} with the source mesh, but may have a different {@link name} or {@link path}, and therefore a different
	 * texture region. */
	getSourceMesh () {
		return this.sourceMesh;
	}

	setSourceMesh (sourceMesh: MeshAttachment | null) {
		this.sourceMesh = sourceMesh;
		if (sourceMesh) {
			this.bones = sourceMesh.bones;
			this.fixedInfluence = sourceMesh.fixedInfluence;
			this.vertices = sourceMesh.vertices;
			this.weightedVertexCount = sourceMesh.weightedVertexCount;
			this.regionUVs = sourceMesh.regionUVs;
			this.triangles = sourceMesh.triangles;
			this.hullLength = sourceMesh.hullLength;
			this.worldVerticesLength = sourceMesh.worldVerticesLength;
			this.edges = sourceMesh.edges;
			this.width = sourceMesh.width;
			this.height = sourceMesh.height;
		}
	}

	/** Returns a new mesh with the {@link sourceMesh} set to this mesh's source mesh, if any, else to this mesh. **/
	newLinkedMesh (): MeshAttachment {
		const mesh = new MeshAttachment(this.name, this.sequence.copy());
		mesh.timelineAttachment = this.timelineAttachment;
		mesh.path = this.path;
		mesh.color.setFromColor(this.color);
		if (this.groups !== null) mesh.groups = [...this.groups];
		mesh.setSourceMesh(this.sourceMesh != null ? this.sourceMesh : this);
		mesh.updateSequence();
		return mesh;
	}

	/** Computes {@link Sequence.getUVs | UVs} for a mesh attachment.
	 * @param uvs Output array for the computed UVs, same length as regionUVs. */
	static computeUVs (region: TextureRegion | null, regionUVs: NumberArrayLike, uvs: NumberArrayLike): void {
		const n = uvs.length;
		let u = 0, v = 0, width = 0, height = 0;
		if (region instanceof TextureAtlasRegion) {
			u = region.u;
			v = region.v;
			const page = region.page;
			const textureWidth = page.width, textureHeight = page.height;
			switch (region.degrees) {
				case 90:
					u -= (region.originalHeight - region.offsetY - region.height) / textureWidth;
					v -= (region.originalWidth - region.offsetX - region.width) / textureHeight;
					width = region.originalHeight / textureWidth;
					height = region.originalWidth / textureHeight;
					for (let i = 0; i < n; i += 2) {
						uvs[i] = u + regionUVs[i + 1] * width;
						uvs[i + 1] = v + (1 - regionUVs[i]) * height;
					}
					return;
				case 180:
					u -= (region.originalWidth - region.offsetX - region.width) / textureWidth;
					v -= region.offsetY / textureHeight;
					width = region.originalWidth / textureWidth;
					height = region.originalHeight / textureHeight;
					for (let i = 0; i < n; i += 2) {
						uvs[i] = u + (1 - regionUVs[i]) * width;
						uvs[i + 1] = v + (1 - regionUVs[i + 1]) * height;
					}
					return;
				case 270:
					u -= region.offsetY / textureWidth;
					v -= region.offsetX / textureHeight;
					width = region.originalHeight / textureWidth;
					height = region.originalWidth / textureHeight;
					for (let i = 0; i < n; i += 2) {
						uvs[i] = u + (1 - regionUVs[i + 1]) * width;
						uvs[i + 1] = v + regionUVs[i] * height;
					}
					return;
				default:
					u -= region.offsetX / textureWidth;
					v -= (region.originalHeight - region.offsetY - region.height) / textureHeight;
					width = region.originalWidth / textureWidth;
					height = region.originalHeight / textureHeight;
			}
		} else if (region == null) {
			u = v = 0;
			width = height = 1;
		} else {
			u = region.u;
			v = region.v;
			width = region.u2 - u;
			height = region.v2 - v;
		}

		for (let i = 0; i < n; i += 2) {
			uvs[i] = u + regionUVs[i] * width;
			uvs[i + 1] = v + regionUVs[i + 1] * height;
		}
	}
}
