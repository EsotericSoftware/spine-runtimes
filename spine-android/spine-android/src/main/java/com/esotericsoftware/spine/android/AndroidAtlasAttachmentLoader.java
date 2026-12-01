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

package com.esotericsoftware.spine.android;

import com.badlogic.gdx.graphics.g2d.TextureAtlas.AtlasRegion;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.utils.Array;
import com.esotericsoftware.spine.Skin;
import com.esotericsoftware.spine.attachments.AttachmentLoader;
import com.esotericsoftware.spine.attachments.BoundingBoxAttachment;
import com.esotericsoftware.spine.attachments.ClippingAttachment;
import com.esotericsoftware.spine.attachments.MeshAttachment;
import com.esotericsoftware.spine.attachments.PathAttachment;
import com.esotericsoftware.spine.attachments.PointAttachment;
import com.esotericsoftware.spine.attachments.RegionAttachment;
import com.esotericsoftware.spine.attachments.ScissorAttachment;
import com.esotericsoftware.spine.attachments.Sequence;
import com.esotericsoftware.spine.vector.Paint;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.Style;

/** An {@link AttachmentLoader} that configures attachments using texture regions from an {@link AndroidTextureAtlas}.
 * <p>
 * See <a href='http://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data'>Loading skeleton data</a> in the
 * Spine Runtimes Guide. */
@SuppressWarnings("javadoc")
public class AndroidAtlasAttachmentLoader implements AttachmentLoader {
	private AndroidTextureAtlas atlas;

	public AndroidAtlasAttachmentLoader (AndroidTextureAtlas atlas) {
		if (atlas == null) throw new IllegalArgumentException("atlas cannot be null.");
		this.atlas = atlas;
	}

	protected void findRegions (String name, String basePath, Sequence sequence) {
		TextureRegion[] regions = sequence.getRegions();
		for (int i = 0, n = regions.length; i < n; i++) {
			String path = sequence.getPath(basePath, i);
			regions[i] = atlas.findRegion(path);
			if (regions[i] == null) throw new RuntimeException("Region not found in atlas: " + path + " (attachment: " + name + ")");
		}
	}

	public RegionAttachment newRegionAttachment (Skin skin, String placeholder, String name, String path, Sequence sequence) {
		findRegions(name, path, sequence);
		return new RegionAttachment(name, sequence);
	}

	public MeshAttachment newMeshAttachment (Skin skin, String placeholder, String name, String path, Sequence sequence) {
		findRegions(name, path, sequence);
		return new MeshAttachment(name, sequence);
	}

	public BoundingBoxAttachment newBoundingBoxAttachment (Skin skin, String placeholder, String name) {
		return new BoundingBoxAttachment(name);
	}

	public ClippingAttachment newClippingAttachment (Skin skin, String placeholder, String name) {
		return new ClippingAttachment(name);
	}

	public PathAttachment newPathAttachment (Skin skin, String placeholder, String name) {
		return new PathAttachment(name);
	}

	public PointAttachment newPointAttachment (Skin skin, String placeholder, String name) {
		return new PointAttachment(name);
	}

	public ShapeAttachment newShapeAttachment (Skin skin, String placeholder, String name, Array<Style> styles) {
		Style[] items = styles.items;
		for (int i = 0, n = styles.size; i < n; i++) {
			Paint texture = items[i].getTexture();
			if (texture != null) findRegions(name, texture.getPath(), texture.getSequence());
		}
		return new ShapeAttachment(name, styles);
	}

	public ScissorAttachment newScissorAttachment (Skin skin, String placeholder, String name) {
		return new ScissorAttachment(name);
	}
}
