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

import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.utils.Null;

/** The setup pose for a {@link Bone}. */
public class BoneData extends PosedData<BonePose> {
	final int index;
	@Null final BoneData parent;
	float length;

	// Nonessential.
	final Color color = new Color(0.61f, 0.61f, 0.61f, 1); // 9b9b9bff
	@Null String icon;
	float iconSize = 1, iconRotation;
	boolean visible;

	public BoneData (int index, String name, @Null BoneData parent) {
		super(name, new BonePose());
		if (index < 0) throw new IllegalArgumentException("index must be >= 0.");
		if (name == null) throw new IllegalArgumentException("name cannot be null.");
		this.index = index;
		this.parent = parent;
	}

	/** Copy constructor. */
	public BoneData (BoneData data, @Null BoneData parent) {
		this(data.index, data.name, parent);
		length = data.length;
		setupPose.set(data.setupPose);
	}

	/** The bone's name, unique across all bones in the skeleton.
	 * <p>
	 * See {@link SkeletonData#findBone(String)} and {@link Skeleton#findBone(String)}. */
	public String getName () { // Do not port.
		return super.getName();
	}

	/** The {@link SkeletonData#bones} and {@link Skeleton#bones} index of this bone. */
	public int getIndex () {
		return index;
	}

	/** The parent bone, or null if this bone is the root. */
	public @Null BoneData getParent () {
		return parent;
	}

	/** The bone's length. */
	public float getLength () {
		return length;
	}

	public void setLength (float length) {
		this.length = length;
	}

	/** The color of the bone as it was in Spine, or a default color if nonessential data was not exported. Bones are not usually
	 * rendered at runtime. */
	public Color getColor () {
		return color;
	}

	/** The bone icon name as it was in Spine, or null if nonessential data was not exported. */
	public @Null String getIcon () {
		return icon;
	}

	public void setIcon (@Null String icon) {
		this.icon = icon;
	}

	/** The bone icon's display size scale, or 1 if nonessential data was not exported. */
	public float getIconSize () {
		return iconSize;
	}

	public void setIconSize (float iconSize) {
		this.iconSize = iconSize;
	}

	/** The bone icon's display rotation in degrees, or 0 if nonessential data was not exported. */
	public float getIconRotation () {
		return iconRotation;
	}

	public void setIconRotation (float iconRotation) {
		this.iconRotation = iconRotation;
	}

	/** False if the bone was hidden in Spine and nonessential data was exported. Does not affect runtime rendering. */
	public boolean getVisible () {
		return visible;
	}

	public void setVisible (boolean visible) {
		this.visible = visible;
	}

	/** Determines how a bone inherits world transforms from parent bones. */
	static public enum Inherit {
		normal, onlyTranslation, noRotationOrReflection, noScale, noScaleOrReflection;

		static public final Inherit[] values = Inherit.values();
	}
}
