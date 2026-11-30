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

package com.esotericsoftware.spine.scene2d;

import java.util.Arrays;

import com.badlogic.gdx.graphics.g2d.Batch;
import com.badlogic.gdx.math.Affine2;
import com.badlogic.gdx.math.Matrix4;
import com.badlogic.gdx.scenes.scene2d.Group;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.gdx.SkeletonRenderer;
import com.esotericsoftware.spine.gdx.SpineBatch;

/** A scene2d group that renders the skeletons of its {@link SkeletonActor} and {@link SkeletonDrawable} descendants together
 * using its renderer. This is much more efficient for skeletons with vector content. The skeletons render after the group's other
 * content, without clipping. {@link SkeletonDrawable}s in groups with their own transform render with this group's transform
 * instead. Descendants using another renderer render immediately, beneath the group's skeletons. The stage must use a
 * {@link SpineBatch}. */
public class SkeletonGroup extends Group {
	static private @Null SkeletonGroup drawing; // Innermost, linked to outer groups by previous.

	private SkeletonRenderer renderer;
	private @Null SkeletonGroup previous;
	private final Matrix4 transform = new Matrix4();
	private final Affine2 inverse = new Affine2(), relative = new Affine2(), temp = new Affine2();

	/** Creates an uninitialized SkeletonGroup. The renderer must be set before use. */
	public SkeletonGroup () {
	}

	public SkeletonGroup (SkeletonRenderer renderer) {
		this.renderer = renderer;
	}

	protected void drawChildren (Batch batch, float parentAlpha) {
		if (drawing(renderer) != null) {
			super.drawChildren(batch, parentAlpha);
			return;
		}
		if (!(batch instanceof SpineBatch spineBatch)) {
			throw new IllegalArgumentException(
				"SkeletonGroup requires the stage to use a SpineBatch: " + batch.getClass().getName());
		}
		transform.set(batch.getTransformMatrix());
		inverse.set(transform).inv();
		previous = drawing;
		drawing = this;
		try {
			super.drawChildren(batch, parentAlpha);
		} finally {
			drawing = previous;
			previous = null;
		}
		while (renderer.draw(spineBatch) != null) {
		}
	}

	/** Returns the transform from this group's coordinates to the batch's current coordinates, or null if they are the same. */
	@Null
	Affine2 relativeTransform (Batch batch) {
		Matrix4 current = batch.getTransformMatrix();
		if (Arrays.equals(current.val, transform.val)) return null;
		return relative.set(inverse).mul(temp.set(current));
	}

	public SkeletonRenderer getRenderer () {
		return renderer;
	}

	public void setRenderer (SkeletonRenderer renderer) {
		this.renderer = renderer;
	}

	/** Returns the innermost group drawing its children that uses the renderer, or null. */
	static @Null SkeletonGroup drawing (SkeletonRenderer renderer) {
		for (SkeletonGroup group = drawing; group != null; group = group.previous)
			if (group.renderer == renderer) return group;
		return null;
	}
}
