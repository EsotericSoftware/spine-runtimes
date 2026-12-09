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

#ifndef Spine_GroupPose_h
#define Spine_GroupPose_h

#include <spine/Pose.h>
#include <spine/BlendPose.h>
#include <spine/Color.h>

namespace spine {
	/// Stores a group's pose.
	class SP_API GroupPose : public BlendPose, public Pose<GroupPose> {
		friend class Group;
		friend class GroupClipTimeline;
		friend class SkeletonJson;
		friend class SkeletonBinary;

	public:
		GroupPose();
		virtual ~GroupPose();

		virtual void set(GroupPose &pose) override;

		/// The color to tint the group. If a dark color is set, this is used as the light color for tint black.
		Color &getColor();

		/// The dark color used to tint this group for tint black. Only valid if hasDarkColor() is true. The dark color's alpha is
		/// not used.
		Color &getDarkColor();

		/// Returns true if this group uses tint black. All of a group's poses must agree whether a dark color is used.
		bool hasDarkColor();
		void setHasDarkColor(bool hasDarkColor);

		/// How much of the clip to hide: 0 shows everything, 1 hides everything. Default 0.5, which with softness 1 leaves coverage
		/// unchanged.
		float getClipThreshold();
		void setClipThreshold(float clipThreshold);

		/// The width of the coverage ramp around the clip threshold's edge center.
		float getClipSoftness();
		void setClipSoftness(float clipSoftness);

	private:
		Color _color;
		Color _darkColor;
		bool _hasDarkColor;
		float _clipThreshold, _clipSoftness;
	};
}

#endif /* Spine_GroupPose_h */
