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

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.Skin;
import com.esotericsoftware.spine.vector.Paint;
import com.esotericsoftware.spine.vector.ShapeAttachment;
import com.esotericsoftware.spine.vector.Style;

/** The interface which can be implemented to customize creating and populating attachments.
 * <p>
 * See <a href='https://esotericsoftware.com/spine-loading-skeleton-data#AttachmentLoader'>Loading skeleton data</a> in the Spine
 * Runtimes Guide. */
public interface AttachmentLoader {
	/** @param sequence The {@link Sequence#getRegions()} may be resolved.
	 * @return May be null to not load the attachment. */
	public @Null RegionAttachment newRegionAttachment (Skin skin, String placeholder, String name, String path, Sequence sequence);

	/** @param sequence The {@link Sequence#getRegions()} may be resolved.
	 * @return May be null to not load the attachment. In that case null should also be returned for child meshes. */
	public @Null MeshAttachment newMeshAttachment (Skin skin, String placeholder, String name, String path, Sequence sequence);

	/** @return May be null to not load the attachment. */
	public @Null BoundingBoxAttachment newBoundingBoxAttachment (Skin skin, String placeholder, String name);

	/** @return May be null to not load the attachment. */
	public @Null ClippingAttachment newClippingAttachment (Skin skin, String placeholder, String name);

	/** @return May be null to not load the attachment. */
	public @Null PathAttachment newPathAttachment (Skin skin, String placeholder, String name);

	/** @return May be null to not load the attachment. */
	public @Null PointAttachment newPointAttachment (Skin skin, String placeholder, String name);

	/** @param styles The {@link Sequence#getRegions()} for each texture {@link Paint} may be resolved.
	 * @return A shape constructed with the styles, or null to not load the attachment. In that case null should also be returned
	 *         for linked shapes. */
	public @Null ShapeAttachment newShapeAttachment (Skin skin, String placeholder, String name, Array<Style> styles);

	/** @return May be null to not load the attachment. */
	public @Null ScissorAttachment newScissorAttachment (Skin skin, String placeholder, String name);

	/** An attachment loader that loads attachments but does not set regions. */
	static public class AttachmentLoaderBase implements AttachmentLoader {
		public RegionAttachment newRegionAttachment (Skin skin, String placeholderName, String name, String path,
			Sequence sequence) {
			return new RegionAttachment(name, sequence);
		}

		public MeshAttachment newMeshAttachment (Skin skin, String placeholderName, String name, String path, Sequence sequence) {
			return new MeshAttachment(name, sequence);
		}

		public BoundingBoxAttachment newBoundingBoxAttachment (Skin skin, String placeholderName, String name) {
			return new BoundingBoxAttachment(name);
		}

		public ClippingAttachment newClippingAttachment (Skin skin, String placeholderName, String name) {
			return new ClippingAttachment(name);
		}

		public PathAttachment newPathAttachment (Skin skin, String placeholderName, String name) {
			return new PathAttachment(name);
		}

		public PointAttachment newPointAttachment (Skin skin, String placeholderName, String name) {
			return new PointAttachment(name);
		}

		public ShapeAttachment newShapeAttachment (Skin skin, String placeholderName, String name, Array<Style> styles) {
			return new ShapeAttachment(name, styles);
		}

		public ScissorAttachment newScissorAttachment (Skin skin, String placeholderName, String name) {
			return new ScissorAttachment(name);
		}
	};

	/** An attachment loader that does not load attachments. */
	static public class AttachmentLoaderNull implements AttachmentLoader {
		public RegionAttachment newRegionAttachment (Skin skin, String placeholder, String name, String path, Sequence sequence) {
			return null;
		}

		public MeshAttachment newMeshAttachment (Skin skin, String placeholder, String name, String path, Sequence sequence) {
			return null;
		}

		public BoundingBoxAttachment newBoundingBoxAttachment (Skin skin, String placeholder, String name) {
			return null;
		}

		public ClippingAttachment newClippingAttachment (Skin skin, String placeholder, String name) {
			return null;
		}

		public PathAttachment newPathAttachment (Skin skin, String placeholder, String name) {
			return null;
		}

		public PointAttachment newPointAttachment (Skin skin, String placeholder, String name) {
			return null;
		}

		public ShapeAttachment newShapeAttachment (Skin skin, String placeholder, String name, Array<Style> styles) {
			return null;
		}

		public ScissorAttachment newScissorAttachment (Skin skin, String placeholder, String name) {
			return null;
		}
	}
}
