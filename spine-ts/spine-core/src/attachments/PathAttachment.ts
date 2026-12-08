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

import type { PathConstraint } from "../PathConstraint.js";
import { Color, Utils } from "../Utils.js";
import type { Attachment } from "./Attachment.js";
import { VertexAttachment } from "./VertexAttachment.js";

/** An attachment whose vertices make up a composite Bezier curve.
 *
 * See {@link PathConstraint} and [Paths](http://esotericsoftware.com/spine-paths) in the Spine User Guide. */
export class PathAttachment extends VertexAttachment {

	/** The lengths along the path in the setup pose from the start of the path to the end of each Bezier curve. */
	lengths: number[] = [];

	/** The distinct {@link getBones} indices in ascending order, or null when there are no weighted vertices. Derived by
	 * {@link setBones}. */
	influenceBones: number[] | null = null;

	/** If true, the start and end knots are connected. */
	closed = false;

	/** If true, additional calculations are performed to make computing positions along the path more accurate so movement along
	 * the path has a constant speed. */
	constantSpeed = false;

	/** The color of the path as it was in Spine. Available only when nonessential data was exported. Paths are not usually
	 * rendered at runtime. */
	color = new Color(1, 0.5, 0, 1); // ff7f00ff

	constructor (name: string) {
		super(name);
	}

	copy (): Attachment {
		const copy = new PathAttachment(this.name);
		this.copyTo(copy);

		copy.lengths = [];
		Utils.arrayCopy(this.lengths, 0, copy.lengths, 0, this.lengths.length);

		if (this.influenceBones !== null) {
			copy.influenceBones = [];
			Utils.arrayCopy(this.influenceBones, 0, copy.influenceBones, 0, this.influenceBones.length);
		}

		copy.closed = this.closed;
		copy.constantSpeed = this.constantSpeed;
		copy.color.setFromColor(this.color);
		return copy;
	}

	override setBones (bones: number[] | null) {
		super.setBones(bones);
		if (bones === null) {
			this.influenceBones = null;
			return;
		}
		const unique: number[] = [];
		let count = 0;
		for (let i = 0, n = bones.length; i < n;) {
			for (let nn = bones[i++] + i; i < nn; i++) {
				const bone = bones[i];
				let ii = 0;
				while (ii < count && unique[ii] !== bone)
					ii++;
				if (ii === count) unique[count++] = bone;
			}
		}
		unique.sort((a, b) => a - b);
		this.influenceBones = unique;
	}
}
