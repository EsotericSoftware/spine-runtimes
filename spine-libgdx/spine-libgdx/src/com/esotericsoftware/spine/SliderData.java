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

package com.esotericsoftware.spine;

import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.TransformConstraintData.FromProperty;

/** Stores the setup pose for a {@link Slider}. */
public class SliderData extends ConstraintData<Slider, SliderPose> {
	Animation animation;
	boolean additive, loop;
	@Null BoneData bone, relative;
	@Null VertexSource vertexSource;
	@Null FromProperty property;
	float offset, scale, max, softness;
	boolean local;

	public SliderData (String name) {
		super(name, new SliderPose());
	}

	public Slider create (Skeleton skeleton) {
		return new Slider(this, skeleton);
	}

	/** The animation the slider will apply. */
	public Animation getAnimation () {
		return animation;
	}

	public void setAnimation (Animation animation) {
		this.animation = animation;
	}

	/** When true, the animation is applied by adding it to the current pose rather than overwriting it. */
	public boolean getAdditive () {
		return additive;
	}

	public void setAdditive (boolean additive) {
		this.additive = additive;
	}

	/** When true, the animation repeats after its duration, otherwise the last frame is used. */
	public boolean getLoop () {
		return loop;
	}

	public void setLoop (boolean loop) {
		this.loop = loop;
	}

	/** When set, the bone's transform property is used to set the slider's {@link SliderPose#time}. */
	public @Null BoneData getBone () {
		return bone;
	}

	public void setBone (@Null BoneData bone) {
		this.bone = bone;
	}

	/** When set, the world transform read from the vertices is used to set the slider's {@link SliderPose#time}, like a
	 * {@link #bone}. */
	public @Null VertexSource getVertexSource () {
		return vertexSource;
	}

	public void setVertexSource (@Null VertexSource vertexSource) {
		this.vertexSource = vertexSource;
	}

	/** When a bone is set, the bone is read relative to this bone. Otherwise distance and direction are relative to the bone's
	 * parent, or the {@link VertexSource#getSlot() slot} bone of a vertex source. */
	public @Null BoneData getRelative () {
		return relative;
	}

	public void setRelative (@Null BoneData relative) {
		this.relative = relative;
	}

	/** When a bone is set, the specified transform property is used to set the slider's {@link SliderPose#time}. */
	public @Null FromProperty getProperty () {
		return property;
	}

	public void setProperty (@Null FromProperty property) {
		this.property = property;
	}

	/** When a bone is set, the offset is added to the property. */
	public float getOffset () {
		return offset;
	}

	public void setOffset (float offset) {
		this.offset = offset;
	}

	/** When a bone is set, this is the scale of the {@link #property} value in relation to the slider time. */
	public float getScale () {
		return scale;
	}

	public void setScale (float scale) {
		this.scale = scale;
	}

	/** When a bone is set, the slider time for the maximum bone property value. Used to wrap angles. */
	public float getMax () {
		return max;
	}

	public void setMax (float max) {
		this.max = max;
	}

	/** When a bone is set and not {@link #loop looping}, a percentage (0-1) of half of the time range from {@link #offset} to
	 * {@link #max}. When greater than 0, the time is clamped to that range and slows within this distance from either end,
	 * reaching it when the bone property is this distance past it. See
	 * {@link com.esotericsoftware.spine.utils.SpineUtils#softClamp(float, float, float, float)}. */
	public float getSoftness () {
		return softness;
	}

	public void setSoftness (float softness) {
		this.softness = softness;
	}

	/** When true and a bone is set, the bone's local transform property is read instead of its world transform. When
	 * {@link #relative} is set, the bone is read in the relative bone's coordinate system instead of world axes. A
	 * {@link #vertexSource} has no local transform, so without a relative bone it is read relative to its slot bone. */
	public boolean getLocal () {
		return local;
	}

	public void setLocal (boolean local) {
		this.local = local;
	}
}
