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

import { type AttachmentLoader, AttachmentLoaderBase } from "./attachments/AttachmentLoader.js";
import { MeshAttachment } from "./attachments/MeshAttachment.js";
import { RegionAttachment } from "./attachments/RegionAttachment.js";
import type { Sequence } from "./attachments/Sequence.js";
import type { Skin } from "./Skin.js";
import type { TextureAtlas, TextureAtlasRegion } from "./TextureAtlas.js";
import { ShapeAttachment } from "./vector/ShapeAttachment.js";
import type { Style } from "./vector/Style.js";

/** An {@link AttachmentLoader} that configures attachments using texture regions from an {@link TextureAtlas}.
 *
 * See [Loading skeleton data](https://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the
 * Spine Runtimes Guide. */
export class AttachmentLoaderAtlas extends AttachmentLoaderBase {
	atlas: TextureAtlas;

	/** If true, {@link findRegion} may return null. If false, an error is raised if the texture region is not found. Default is
	 * false. */
	allowMissingRegions: boolean;

	constructor (atlas: TextureAtlas, allowMissingRegions = false) {
		super();
		if (atlas == null) throw new Error("atlas cannot be null.");
		this.atlas = atlas;
		this.allowMissingRegions = allowMissingRegions;
	}

	/** Sets each {@link Sequence.regions} by calling {@link findRegion} for each texture region using
	 * {@link Sequence.getPath}. */
	protected findSequenceRegions (name: string, basePath: string, sequence: Sequence) {
		const regions = sequence.regions;
		for (let i = 0, n = regions.length; i < n; i++)
			regions[i] = this.findRegion(name, sequence.getPath(basePath, i));
	}

	/** Looks for the region with the specified path. If not found and {@link allowMissingRegions} is false, an error is
	 * raised. */
	protected findRegion (name: string, path: string): TextureAtlasRegion | null {
		const region = this.atlas.findRegion(path);
		if (region == null && !this.allowMissingRegions)
			throw new Error(`Region not found in atlas: ${path} (attachment: ${name})`);
		return region;
	}

	override newRegionAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): RegionAttachment {
		this.findSequenceRegions(name, path, sequence);
		return new RegionAttachment(name, sequence);
	}

	override newMeshAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): MeshAttachment {
		this.findSequenceRegions(name, path, sequence);
		return new MeshAttachment(name, sequence);
	}

	protected findStyleRegions (name: string, styles: Style[]) {
		for (let i = 0, n = styles.length; i < n; i++) {
			const texture = styles[i].texture;
			// biome-ignore lint/style/noNonNullAssertion: a texture paint has a path and a sequence
			if (texture != null) this.findSequenceRegions(name, texture.path!, texture.sequence!);
		}
	}

	override newShapeAttachment (skin: Skin, placeholder: string, name: string, styles: Style[]): ShapeAttachment {
		this.findStyleRegions(name, styles);
		return new ShapeAttachment(name, styles);
	}
}
