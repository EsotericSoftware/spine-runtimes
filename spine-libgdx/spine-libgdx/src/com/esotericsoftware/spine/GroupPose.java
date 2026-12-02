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

/** Stores a group's pose. */
public class GroupPose extends BlendPose implements Pose<GroupPose> {
	final Color color = new Color(1, 1, 1, 1);
	@Null Color darkColor;
	float clipThreshold = 0.5f, clipSoftness = 1;

	public void set (GroupPose pose) {
		color.set(pose.color);
		if (darkColor != null) darkColor.set(pose.darkColor);
		clipThreshold = pose.clipThreshold;
		clipSoftness = pose.clipSoftness;
		setBlend(pose);
	}

	/** The color to tint the group. If {@link #darkColor} is set, this is used as the light color for tint black. */
	public Color getColor () {
		return color;
	}

	/** The dark color used to tint this group for tint black, or null if tint black is not used. The dark color's alpha is not
	 * used. */
	public @Null Color getDarkColor () {
		return darkColor;
	}

	/** Sets the dark color, or null to disable tint black. All of a group's poses must agree whether a dark color is used: set on
	 * the setup pose before skeletons are constructed. */
	public void setDarkColor (@Null Color darkColor) {
		this.darkColor = darkColor;
	}

	/** How much of the clip to hide: 0 shows everything, 1 hides everything. Default 0.5, which with softness 1 leaves coverage
	 * unchanged. */
	public float getClipThreshold () {
		return clipThreshold;
	}

	public void setClipThreshold (float clipThreshold) {
		this.clipThreshold = clipThreshold;
	}

	/** The width of the coverage ramp around the {@link #getClipThreshold() threshold}'s edge center. Smaller values give harder
	 * edges, down to an antialiased edge at 0. Default 1. */
	public float getClipSoftness () {
		return clipSoftness;
	}

	public void setClipSoftness (float clipSoftness) {
		this.clipSoftness = clipSoftness;
	}
}
