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

import type { Disposable, Restorable } from "@esotericsoftware/spine-core";
import { GL_ARRAY_BUFFER, GL_DYNAMIC_DRAW, GL_ELEMENT_ARRAY_BUFFER, GL_FLOAT, GL_STATIC_DRAW, GL_UNSIGNED_BYTE, GL_UNSIGNED_SHORT } from "./GL.js";
import type { Shader } from "./Shader.js";
import { ManagedWebGLRenderingContext } from "./WebGL.js";

/** Vertices with attributes in a vertex buffer, and optional indices in an index buffer. Vertices and
 * indices are copied when set and uploaded when the mesh is next bound, or immediately while it is bound. A lost context
 * uploads them again. */
export class Mesh implements Disposable, Restorable {
	readonly context: ManagedWebGLRenderingContext;
	readonly attributes: VertexAttribute[];
	/** The floats per vertex: one for each {@link VertexAttributeType.ColorPacked} attribute. */
	readonly vertexSize: number;
	private readonly usage: number;
	private vertices: Float32Array;
	private verticesLength = 0;
	private verticesBuffer: WebGLBuffer | null = null;
	private verticesDirty = true;
	private indices: Uint16Array;
	private indicesLength = 0;
	private indicesBuffer: WebGLBuffer | null = null;
	private indicesDirty = true;
	private bound = false;

	/** @param isStatic True if the vertices and indices are rarely changed. */
	constructor (context: ManagedWebGLRenderingContext | WebGLRenderingContext, isStatic: boolean, maxVertices: number,
		maxIndices: number, ...attributes: VertexAttribute[]) {
		this.context = context instanceof ManagedWebGLRenderingContext ? context : new ManagedWebGLRenderingContext(context);
		this.attributes = attributes;
		let vertexSize = 0;
		for (const attribute of attributes) {
			attribute.offset = vertexSize << 2;
			vertexSize += attribute.size();
		}
		this.vertexSize = vertexSize;
		this.usage = isStatic ? GL_STATIC_DRAW : GL_DYNAMIC_DRAW;
		this.vertices = new Float32Array(maxVertices * vertexSize);
		this.indices = new Uint16Array(maxIndices);
		this.context.addRestorable(this);
	}

	getMaxVertices (): number {
		return this.vertices.length / this.vertexSize;
	}

	getNumVertices (): number {
		return this.verticesLength / this.vertexSize;
	}

	getMaxIndices (): number {
		return this.indices.length;
	}

	getNumIndices (): number {
		return this.indicesLength;
	}

	/** Copies the vertices, uploaded at the next bind or immediately while bound.
	 * @param count The number of floats. */
	setVertices (vertices: ArrayLike<number>, offset = 0, count = vertices.length) {
		if (count > this.vertices.length) throw new Error(`Mesh can't store more than ${this.getMaxVertices()} vertices: ${count / this.vertexSize}`);
		if (vertices instanceof Float32Array)
			this.vertices.set(vertices.subarray(offset, offset + count));
		else {
			const dest = this.vertices;
			for (let i = 0; i < count; i++)
				dest[i] = vertices[offset + i];
		}
		this.verticesLength = count;
		this.verticesDirty = true;
		if (this.bound) this.uploadVertices();
	}

	/** Copies the indices, uploaded at the next bind or immediately while bound. */
	setIndices (indices: ArrayLike<number>, offset = 0, count = indices.length) {
		if (count > this.indices.length) throw new Error(`Mesh can't store more than ${this.indices.length} indices: ${count}`);
		if (indices instanceof Uint16Array)
			this.indices.set(indices.subarray(offset, offset + count));
		else {
			const dest = this.indices;
			for (let i = 0; i < count; i++)
				dest[i] = indices[offset + i];
		}
		this.indicesLength = count;
		this.indicesDirty = true;
		if (this.bound) this.uploadIndices();
	}

	/** Binds the buffers and enables the shader's attributes, uploading changed vertices and indices. */
	bind (shader: Shader) {
		const gl = this.context.gl;
		if (!this.verticesBuffer) this.verticesBuffer = gl.createBuffer();
		gl.bindBuffer(GL_ARRAY_BUFFER, this.verticesBuffer);
		if (this.verticesDirty) this.uploadVertices();
		const stride = this.vertexSize << 2;
		for (const attribute of this.attributes) {
			const location = shader.getAttributeLocation(attribute.name);
			if (location < 0) continue;
			gl.enableVertexAttribArray(location);
			if (attribute.type === VertexAttributeType.ColorPacked)
				gl.vertexAttribPointer(location, 4, GL_UNSIGNED_BYTE, true, stride, attribute.offset);
			else
				gl.vertexAttribPointer(location, attribute.numComponents, GL_FLOAT, false, stride, attribute.offset);
		}
		if (this.indices.length > 0) {
			if (!this.indicesBuffer) this.indicesBuffer = gl.createBuffer();
			gl.bindBuffer(GL_ELEMENT_ARRAY_BUFFER, this.indicesBuffer);
			if (this.indicesDirty) this.uploadIndices();
		}
		this.bound = true;
	}

	/** Disables the shader's attributes and unbinds the buffers. */
	unbind (shader: Shader) {
		const gl = this.context.gl;
		for (const attribute of this.attributes) {
			const location = shader.getAttributeLocation(attribute.name);
			if (location >= 0) gl.disableVertexAttribArray(location);
		}
		gl.bindBuffer(GL_ARRAY_BUFFER, null);
		if (this.indices.length > 0) gl.bindBuffer(GL_ELEMENT_ARRAY_BUFFER, null);
		this.bound = false;
	}

	/** Draws the indices, or the vertices if the mesh has none.
	 * @param offset The first index or vertex.
	 * @param count The number of indices or vertices.
	 * @param autoBind If false, the mesh must be bound with the shader. */
	render (shader: Shader, primitiveType: number, offset = 0,
		count = this.indicesLength > 0 ? this.indicesLength : this.getNumVertices(), autoBind = true) {
		if (count === 0) return;
		if (autoBind) this.bind(shader);
		const gl = this.context.gl;
		if (this.indicesLength > 0)
			gl.drawElements(primitiveType, count, GL_UNSIGNED_SHORT, offset << 1);
		else
			gl.drawArrays(primitiveType, offset, count);
		if (autoBind) this.unbind(shader);
	}

	private uploadVertices () {
		const gl = this.context.gl;
		gl.bindBuffer(GL_ARRAY_BUFFER, this.verticesBuffer);
		gl.bufferData(GL_ARRAY_BUFFER, this.vertices.subarray(0, this.verticesLength), this.usage);
		this.verticesDirty = false;
	}

	private uploadIndices () {
		const gl = this.context.gl;
		gl.bindBuffer(GL_ELEMENT_ARRAY_BUFFER, this.indicesBuffer);
		gl.bufferData(GL_ELEMENT_ARRAY_BUFFER, this.indices.subarray(0, this.indicesLength), this.usage);
		this.indicesDirty = false;
	}

	restore () {
		this.verticesBuffer = null;
		this.indicesBuffer = null;
		this.verticesDirty = true;
		this.indicesDirty = true;
		this.bound = false;
	}

	dispose () {
		this.context.removeRestorable(this);
		const gl = this.context.gl;
		gl.deleteBuffer(this.verticesBuffer);
		gl.deleteBuffer(this.indicesBuffer);
		this.verticesBuffer = null;
		this.indicesBuffer = null;
	}
}

/** A vertex attribute of a {@link Mesh}. */
export class VertexAttribute {
	/** The attribute's byte offset in a vertex, set by the mesh. */
	offset = 0;

	/** @param numComponents The vector size in the shader: 4 for {@link VertexAttributeType.ColorPacked}. */
	constructor (public name: string, public numComponents: number, public type = VertexAttributeType.Float) {
	}

	/** Returns the floats the attribute takes in a vertex. */
	size (): number {
		return this.type === VertexAttributeType.ColorPacked ? 1 : this.numComponents;
	}
}

export enum VertexAttributeType {
	/** Floats, one per component. */
	Float,
	/** RGBA as 4 normalized unsigned bytes packed in one float, see {@link SpineBatch.toFloatBits}. */
	ColorPacked
}
