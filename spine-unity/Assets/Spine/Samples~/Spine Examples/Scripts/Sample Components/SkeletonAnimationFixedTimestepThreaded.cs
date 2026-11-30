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

using Spine.Unity;
using UnityEngine;

/// <summary>
/// To use this example component, add it to your SkeletonAnimation Spine GameObject.
/// This component changes SkeletonAnimation.UpdateMode and delta time accordingly to achieve stepped updates.
/// Compatible with threaded animation updates.
/// </summary>
public class SkeletonAnimationFixedTimestepThreaded : MonoBehaviour {
	#region Inspector
	public SkeletonAnimation skeletonAnimation;

	[Tooltip("The duration of each frame in seconds. For 12 fps: enter '1/12' in the Unity inspector.")]
	public float frameDeltaTime = 1 / 15f;

	[Header("Advanced")]
	[Tooltip("The maximum number of fixed timesteps. If the game framerate drops below the If the framerate is consistently faster than the limited frames, this does nothing.")]
	public int maxFrameSkip = 4;

	[Tooltip("If enabled, the Skeleton mesh will be updated only on the same frame when the animation and skeleton are updated. Disable this or call SkeletonAnimation.LateUpdate yourself if you are modifying the Skeleton using other components that don't run in the same fixed timestep.")]
	public bool frameskipMeshUpdate = true;

	[Tooltip("This is the amount the internal accumulator starts with. Set it to some fraction of your frame delta time if you want to stagger updates between multiple skeletons.")]
	public float timeOffset;
	#endregion

	float accumulatedTime = 0;

	void OnValidate () {
		skeletonAnimation = GetComponent<SkeletonAnimation>();
		if (frameDeltaTime <= 0) frameDeltaTime = 1 / 60f;
		if (maxFrameSkip < 1) maxFrameSkip = 1;
	}

	void Awake () {
		accumulatedTime = timeOffset;
	}

	void OnEnable () {
		skeletonAnimation.DeltaTimeOverride += OverrideDeltaTime;
	}

	void OnDisable () {
		skeletonAnimation.DeltaTimeOverride -= OverrideDeltaTime;
	}

	void OverrideDeltaTime (SkeletonAnimationBase animation, ref float deltaTime) {
		accumulatedTime += deltaTime;

		float frames = 0;
		while (accumulatedTime >= frameDeltaTime) {
			frames++;
			if (frames > maxFrameSkip) break;
			accumulatedTime -= frameDeltaTime;
		}

		deltaTime = frames * frameDeltaTime;
		if (frames > 0 || !frameskipMeshUpdate) {
			animation.UpdateMode = UpdateMode.FullUpdate;
		} else {
			animation.UpdateMode = UpdateMode.Nothing;
		}
	}
}
