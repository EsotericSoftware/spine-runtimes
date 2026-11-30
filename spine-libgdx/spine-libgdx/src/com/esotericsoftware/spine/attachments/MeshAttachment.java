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

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.g2d.TextureAtlas.AtlasRegion;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

/** An attachment that displays a textured mesh. A mesh has hull vertices and internal vertices within the hull. Holes are not
 * supported. Each vertex has UVs (texture coordinates) and triangles that are used to map an image on to the mesh.
 * <p>
 * See <a href="https://esotericsoftware.com/spine-meshes">Mesh attachments</a> in the Spine User Guide. */
public class MeshAttachment extends VertexAttachment implements HasSequence {
	final Sequence sequence;
	float[] regionUVs;
	private short[] triangles;
	private int hullLength;
	private String path;
	private final Color color = new Color(1, 1, 1, 1);
	private @Null MeshAttachment sourceMesh;

	// Nonessential.
	private @Null short[] edges;
	private float width, height;

	public MeshAttachment (String name, Sequence sequence) {
		super(name);
		if (sequence == null) throw new IllegalArgumentException("sequence cannot be null.");
		this.sequence = sequence;
	}

	/** Copy constructor. Use {@link #newLinkedMesh()} if the other mesh is a linked mesh. */
	protected MeshAttachment (MeshAttachment other) {
		super(other);

		if (sourceMesh != null) throw new IllegalArgumentException("Use newLinkedMesh to copy a linked mesh.");

		path = other.path;
		color.set(other.color);
		regionUVs = Arrays.copyOf(other.regionUVs, other.regionUVs.length);
		triangles = Arrays.copyOf(other.triangles, other.triangles.length);
		hullLength = other.hullLength;
		sequence = new Sequence(other.sequence);

		// Nonessential.
		if (other.edges != null) edges = Arrays.copyOf(other.edges, other.edges.length);
		width = other.width;
		height = other.height;
	}

	/** The UV pair for each vertex, normalized within the texture region. */
	public float[] getRegionUVs () {
		return regionUVs;
	}

	/** Sets the texture coordinates for the region. The values are u,v pairs for each vertex. */
	public void setRegionUVs (float[] regionUVs) {
		this.regionUVs = regionUVs;
	}

	/** Triplets of vertex indices which describe the mesh's triangulation. */
	public short[] getTriangles () {
		return triangles;
	}

	public void setTriangles (short[] triangles) {
		this.triangles = triangles;
	}

	/** The number of entries at the beginning of {@link #vertices} that make up the mesh hull. */
	public int getHullLength () {
		return hullLength;
	}

	public void setHullLength (int hullLength) {
		this.hullLength = hullLength;
	}

	public Sequence getSequence () {
		return sequence;
	}

	public void updateSequence () {
		sequence.update(this);
	}

	public String getPath () {
		return path;
	}

	public void setPath (String path) {
		this.path = path;
	}

	public Color getColor () {
		return color;
	}

	public void setEdges (short[] edges) {
		this.edges = edges;
	}

	/** Vertex index pairs describing edges for controlling triangulation, or null if nonessential data was not exported. Mesh
	 * triangles do not cross edges. Triangulation is not performed at runtime. */
	public @Null short[] getEdges () {
		return edges;
	}

	/** The width of the mesh's image, or zero if nonessential data was not exported. */
	public float getWidth () {
		return width;
	}

	public void setWidth (float width) {
		this.width = width;
	}

	/** The height of the mesh's image, or zero if nonessential data was not exported. */
	public float getHeight () {
		return height;
	}

	public void setHeight (float height) {
		this.height = height;
	}

	/** The source mesh if this is a linked mesh, else null. A linked mesh shares the {@link #bones}, {@link #vertices},
	 * {@link #weightedVertexCount}, {@link #regionUVs}, {@link #triangles}, {@link #hullLength}, {@link #edges}, {@link #width},
	 * and {@link #height} with the source mesh, but may have a different {@link #name} or {@link #path}, and therefore a different
	 * texture region. */
	public @Null MeshAttachment getSourceMesh () {
		return sourceMesh;
	}

	public void setSourceMesh (@Null MeshAttachment sourceMesh) {
		this.sourceMesh = sourceMesh;
		if (sourceMesh != null) {
			bones = sourceMesh.bones;
			fixedInfluence = sourceMesh.fixedInfluence;
			vertices = sourceMesh.vertices;
			weightedVertexCount = sourceMesh.weightedVertexCount;
			regionUVs = sourceMesh.regionUVs;
			triangles = sourceMesh.triangles;
			hullLength = sourceMesh.hullLength;
			worldVerticesLength = sourceMesh.worldVerticesLength;
			edges = sourceMesh.edges;
			width = sourceMesh.width;
			height = sourceMesh.height;
		}
	}

	/** Returns a new mesh with the {@link #sourceMesh} set to this mesh's source mesh, if any, else to this mesh. */
	public MeshAttachment newLinkedMesh () {
		var mesh = new MeshAttachment(name, new Sequence(sequence));
		mesh.timelineAttachment = timelineAttachment;
		mesh.path = path;
		mesh.color.set(color);
		if (groups != null) mesh.groups = new Array(groups);
		mesh.setSourceMesh(sourceMesh != null ? sourceMesh : this);
		mesh.updateSequence();
		return mesh;
	}

	public MeshAttachment copy () {
		return sourceMesh != null ? newLinkedMesh() : new MeshAttachment(this);
	}

	/** Computes {@link Sequence#getUVs(int) UVs} for a mesh attachment.
	 * @param uvs Output array for the computed UVs, same length as regionUVs. */
	static void computeUVs (@Null TextureRegion region, float[] regionUVs, float[] uvs) {
		int n = uvs.length;
		float u, v, width, height;
		if (region instanceof AtlasRegion r) {
			u = r.getU();
			v = r.getV();
			float textureWidth = r.getTexture().getWidth(), textureHeight = r.getTexture().getHeight();
			switch (r.degrees) {
			case 90 -> {
				u -= (r.originalHeight - r.offsetY - r.packedWidth) / textureWidth;
				v -= (r.originalWidth - r.offsetX - r.packedHeight) / textureHeight;
				width = r.originalHeight / textureWidth;
				height = r.originalWidth / textureHeight;
				for (int i = 0; i < n; i += 2) {
					uvs[i] = u + regionUVs[i + 1] * width;
					uvs[i + 1] = v + (1 - regionUVs[i]) * height;
				}
				return;
			}
			case 180 -> {
				u -= (r.originalWidth - r.offsetX - r.packedWidth) / textureWidth;
				v -= r.offsetY / textureHeight;
				width = r.originalWidth / textureWidth;
				height = r.originalHeight / textureHeight;
				for (int i = 0; i < n; i += 2) {
					uvs[i] = u + (1 - regionUVs[i]) * width;
					uvs[i + 1] = v + (1 - regionUVs[i + 1]) * height;
				}
				return;
			}
			case 270 -> {
				u -= r.offsetY / textureWidth;
				v -= r.offsetX / textureHeight;
				width = r.originalHeight / textureWidth;
				height = r.originalWidth / textureHeight;
				for (int i = 0; i < n; i += 2) {
					uvs[i] = u + (1 - regionUVs[i + 1]) * width;
					uvs[i + 1] = v + regionUVs[i] * height;
				}
				return;
			}
			default -> {
				u -= r.offsetX / textureWidth;
				v -= (r.originalHeight - r.offsetY - r.packedHeight) / textureHeight;
				width = r.originalWidth / textureWidth;
				height = r.originalHeight / textureHeight;
			}
			}
		} else if (region == null) {
			u = v = 0;
			width = height = 1;
		} else {
			u = region.getU();
			v = region.getV();
			width = region.getU2() - u;
			height = region.getV2() - v;
		}
		for (int i = 0; i < n; i += 2) {
			uvs[i] = u + regionUVs[i] * width;
			uvs[i + 1] = v + regionUVs[i + 1] * height;
		}
	}
}
