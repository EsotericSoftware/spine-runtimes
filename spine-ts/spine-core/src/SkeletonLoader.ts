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

import type { AttachmentLoader } from "./attachments/AttachmentLoader.js";
import type { SkeletonData } from "./SkeletonData.js";

/** Base class for loading skeleton data.
 *
 * See [JSON and binary data](http://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the Spine
 * Runtimes Guide. */
export abstract class SkeletonLoader {
	attachmentLoader: AttachmentLoader;

	private _scale = 1;

	/** Scales bone positions, image sizes, and translations as they are loaded. This allows different size images to be used at
	 * runtime than were used in Spine.
	 *
	 * See [Scaling](http://esotericsoftware.com/spine-loading-skeleton-data#Scaling) in the Spine Runtimes Guide. */
	get scale (): number {
		return this._scale;
	}

	set scale (scale: number) {
		if (scale === 0) throw new Error("scale cannot be 0.");
		this._scale = scale;
	}

	/** When true (the default), loading data exported by a Spine version whose format differs from this runtime's throws an
	 * error. When false, any version is loaded, which may fail or load incorrectly. */
	versionCheck = true;

	/** Creates a skeleton loader that loads attachments using the specified attachment loader.
	 *
	 * See [Loading skeleton data](http://esotericsoftware.com/spine-loading-skeleton-data#JSON-and-binary-data) in the Spine
	 * Runtimes Guide. */
	constructor (attachmentLoader: AttachmentLoader) {
		if (attachmentLoader == null) throw new Error("attachmentLoader cannot be null.");
		this.attachmentLoader = attachmentLoader;
	}

	// biome-ignore lint/suspicious/noExplicitAny: the JSON loader also takes parsed JSON
	abstract readSkeletonData (data: any): SkeletonData;

	protected checkVersion (version: string | null) {
		if (this.versionCheck && version != null && !version.startsWith("5.0.")) {
			throw new Error(`Skeleton data exported by Spine ${version} is incompatible with this runtime, which requires Spine 5.0 exports.`);
		}
	}
}
