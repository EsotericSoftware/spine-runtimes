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

import { RenderCommands } from "./RenderCommands.js";
import { RenderSettings } from "./RenderSettings.js";

/** Available rendering device capabilities and features. */
export class Capabilities {
	/** Samplers the vector program binds: data, paint, clip, and feather. */
	static readonly VECTOR_SAMPLERS = 4;

	/** Samplers a group clipped raster draw binds: texture and clip. */
	static readonly CLIP_SAMPLERS = 2;

	/** Samplers a special blend mode's composite binds: texture, clip, and backdrop. */
	static readonly BACKDROP_SAMPLERS = 3;

	readonly floatTextures: boolean;
	readonly fragmentHighp: boolean;
	readonly derivatives: boolean;

	/** Fragment samplers the runtime's programs may bind: the device's texture units less those the backend reserves, eg host
	 * batch shaders' units. */
	readonly maxFragmentSamplers: number;

	readonly maxTextureSize: number;
	readonly rgba8Target: boolean;
	readonly r8Target: boolean;

	/** Min and max blend equations, else darken and lighten blend as normal. */
	readonly blendMinMax: boolean;

	readonly maxClipPageSize: number;
	readonly vector: boolean;

	/** Solid feathers wider than {@link RenderSettings.VECTOR_FEATHER_BUFFER} render at reduced resolution into a feather
	 * atlas. */
	readonly bufferedFeathers: boolean;

	/** Clip render targets and clip sampling raster shaders. */
	readonly clipTargets: boolean;

	/** Combined scope buffers and composite shaders, else combined groups render uncombined. */
	readonly combinedGroups: boolean;

	/** Derives features from the device capabilities. */
	constructor (floatTextures: boolean, fragmentHighp: boolean, derivatives: boolean, maxFragmentSamplers: number,
		maxTextureSize: number, rgba8Target: boolean, r8Target: boolean, blendMinMax: boolean) {
		this.floatTextures = floatTextures;
		this.fragmentHighp = fragmentHighp;
		this.derivatives = derivatives;
		this.maxFragmentSamplers = maxFragmentSamplers;
		this.maxTextureSize = maxTextureSize;
		this.rgba8Target = rgba8Target;
		this.r8Target = r8Target;
		this.blendMinMax = blendMinMax;
		this.maxClipPageSize = fragmentHighp ? maxTextureSize : Math.min(maxTextureSize, 1024);
		this.vector = RenderSettings.RENDER_VECTOR && floatTextures && fragmentHighp && derivatives
			&& maxFragmentSamplers >= Capabilities.VECTOR_SAMPLERS && maxTextureSize >= RenderCommands.DATA_WIDTH;
		this.bufferedFeathers = this.vector && rgba8Target;
		this.clipTargets = (r8Target || rgba8Target) && maxFragmentSamplers >= Capabilities.CLIP_SAMPLERS;
		this.combinedGroups = rgba8Target;
	}
}
