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

import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.TransformConstraintData.FromDirection;
import com.esotericsoftware.spine.TransformConstraintData.FromDistance;
import com.esotericsoftware.spine.TransformConstraintData.FromProperty;
import com.esotericsoftware.spine.TransformConstraintData.FromRotate;
import com.esotericsoftware.spine.TransformConstraintData.FromScaleX;
import com.esotericsoftware.spine.TransformConstraintData.FromScaleY;
import com.esotericsoftware.spine.TransformConstraintData.FromShearY;
import com.esotericsoftware.spine.TransformConstraintData.FromX;
import com.esotericsoftware.spine.TransformConstraintData.FromY;
import com.esotericsoftware.spine.TransformConstraintData.ToDirection;
import com.esotericsoftware.spine.TransformConstraintData.ToDistance;
import com.esotericsoftware.spine.TransformConstraintData.ToProperty;
import com.esotericsoftware.spine.TransformConstraintData.ToRotate;
import com.esotericsoftware.spine.TransformConstraintData.ToScaleX;
import com.esotericsoftware.spine.TransformConstraintData.ToScaleY;
import com.esotericsoftware.spine.TransformConstraintData.ToShearY;
import com.esotericsoftware.spine.TransformConstraintData.ToX;
import com.esotericsoftware.spine.TransformConstraintData.ToY;

/** Stores the setup pose for a {@link RangeConstraint}. */
public class RangeConstraintData extends ConstraintData<RangeConstraint, RangeConstraintPose> {
	final Array<BoneData> bones = new Array(true, 0, BoneData[]::new);
	@Null BoneData relative;
	boolean local;
	final Array<RangeProperty> properties = new Array(true, 1, RangeProperty[]::new);

	public RangeConstraintData (String name) {
		super(name, new RangeConstraintPose());
	}

	public RangeConstraint create (Skeleton skeleton) {
		return new RangeConstraint(this, skeleton);
	}

	/** The bones that will be limited by this range constraint. */
	public Array<BoneData> getBones () {
		return bones;
	}

	/** When set, the constrained bones are limited relative to this bone, see {@link #getLocal()}. Otherwise distance and
	 * direction are relative to each constrained bone's parent. */
	public @Null BoneData getRelative () {
		return relative;
	}

	public void setRelative (@Null BoneData relative) {
		this.relative = relative;
	}

	/** Limits the constrained bones' local transforms instead of their world transforms. When {@link #relative} is set, rotation,
	 * scale, and shear are limited in the relative bone's coordinate system, and this limits the position in it instead of along
	 * world axes from the relative bone. */
	public boolean getLocal () {
		return local;
	}

	public void setLocal (boolean local) {
		this.local = local;
	}

	/** The limited properties. Each has a minimum and maximum in the {@link RangeConstraintPose#getLimits() pose}. */
	public Array<RangeProperty> getProperties () {
		return properties;
	}

	/** A bone property limited by a {@link RangeConstraint}. */
	static public enum RangeProperty {
		rotate(new FromRotate(), new ToRotate()), //
		x(new FromX(), new ToX()), //
		y(new FromY(), new ToY()), //
		scaleX(new FromScaleX(), new ToScaleX()), //
		scaleY(new FromScaleY(), new ToScaleY()), //
		shearY(new FromShearY(), new ToShearY()), //
		distance(new FromDistance(), new ToDistance()), //
		direction(new FromDirection(), new ToDirection());

		static public final RangeProperty[] values = values();

		final FromProperty from;
		final ToProperty to;

		RangeProperty (FromProperty from, ToProperty to) {
			this.from = from;
			this.to = to;
		}

		/** True when the value is an angle that is wrapped to within 180 degrees of the middle of the range. Local rotation is not
		 * wrapped, so the limits apply to the keyed value. */
		public boolean wrap (boolean local) {
			return switch (this) {
			case rotate -> !local;
			case direction -> true;
			default -> false;
			};
		}
	}
}
