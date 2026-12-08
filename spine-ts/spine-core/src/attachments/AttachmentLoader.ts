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

import type { Skin } from "../Skin.js";
import type { Paint } from "../vector/Paint.js";
import { ShapeAttachment } from "../vector/ShapeAttachment.js";
import type { Style } from "../vector/Style.js";
import { BoundingBoxAttachment } from "./BoundingBoxAttachment.js";
import { ClippingAttachment } from "./ClippingAttachment.js";
import { MeshAttachment } from "./MeshAttachment.js";
import { PathAttachment } from "./PathAttachment.js";
import { PointAttachment } from "./PointAttachment.js";
import { RegionAttachment } from "./RegionAttachment.js";
import { ScissorAttachment } from "./ScissorAttachment.js";
import type { Sequence } from "./Sequence.js";

/** The interface which can be implemented to customize creating and populating attachments.
 *
 * See [Loading skeleton data](https://esotericsoftware.com/spine-loading-skeleton-data#AttachmentLoader) in the Spine
 * Runtimes Guide. */
export interface AttachmentLoader {
	/** @param sequence The {@link Sequence.regions} may be resolved.
	 * @return May be null to not load the attachment. */
	newRegionAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): RegionAttachment | null;

	/** @param sequence The {@link Sequence.regions} may be resolved.
	 * @return May be null to not load the attachment. In that case null should also be returned for child meshes. */
	newMeshAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): MeshAttachment | null;

	/** @return May be null to not load the attachment. */
	newBoundingBoxAttachment (skin: Skin, placeholder: string, name: string): BoundingBoxAttachment | null;

	/** @return May be null to not load the attachment. */
	newClippingAttachment (skin: Skin, placeholder: string, name: string): ClippingAttachment | null;

	/** @return May be null to not load the attachment. */
	newPathAttachment (skin: Skin, placeholder: string, name: string): PathAttachment | null;

	/** @return May be null to not load the attachment. */
	newPointAttachment (skin: Skin, placeholder: string, name: string): PointAttachment | null;

	/** @param styles The {@link Sequence.regions} for each texture {@link Paint} may be resolved.
	 * @return A shape constructed with the styles, or null to not load the attachment. In that case null should also be returned
	 *         for linked shapes. */
	newShapeAttachment (skin: Skin, placeholder: string, name: string, styles: Style[]): ShapeAttachment | null;

	/** @return May be null to not load the attachment. */
	newScissorAttachment (skin: Skin, placeholder: string, name: string): ScissorAttachment | null;
}

/** An attachment loader that loads attachments but does not set regions. */
export class AttachmentLoaderBase implements AttachmentLoader {
	newRegionAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): RegionAttachment {
		return new RegionAttachment(name, sequence);
	}

	newMeshAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): MeshAttachment {
		return new MeshAttachment(name, sequence);
	}

	newBoundingBoxAttachment (skin: Skin, placeholder: string, name: string): BoundingBoxAttachment {
		return new BoundingBoxAttachment(name);
	}

	newClippingAttachment (skin: Skin, placeholder: string, name: string): ClippingAttachment {
		return new ClippingAttachment(name);
	}

	newPathAttachment (skin: Skin, placeholder: string, name: string): PathAttachment {
		return new PathAttachment(name);
	}

	newPointAttachment (skin: Skin, placeholder: string, name: string): PointAttachment {
		return new PointAttachment(name);
	}

	newShapeAttachment (skin: Skin, placeholder: string, name: string, styles: Style[]): ShapeAttachment {
		return new ShapeAttachment(name, styles);
	}

	newScissorAttachment (skin: Skin, placeholder: string, name: string): ScissorAttachment {
		return new ScissorAttachment(name);
	}
}

/** An attachment loader that does not load attachments. */
export class AttachmentLoaderNull implements AttachmentLoader {
	newRegionAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): RegionAttachment | null {
		return null;
	}

	newMeshAttachment (skin: Skin, placeholder: string, name: string, path: string, sequence: Sequence): MeshAttachment | null {
		return null;
	}

	newBoundingBoxAttachment (skin: Skin, placeholder: string, name: string): BoundingBoxAttachment | null {
		return null;
	}

	newClippingAttachment (skin: Skin, placeholder: string, name: string): ClippingAttachment | null {
		return null;
	}

	newPathAttachment (skin: Skin, placeholder: string, name: string): PathAttachment | null {
		return null;
	}

	newPointAttachment (skin: Skin, placeholder: string, name: string): PointAttachment | null {
		return null;
	}

	newShapeAttachment (skin: Skin, placeholder: string, name: string, styles: Style[]): ShapeAttachment | null {
		return null;
	}

	newScissorAttachment (skin: Skin, placeholder: string, name: string): ScissorAttachment | null {
		return null;
	}
}
