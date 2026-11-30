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

using Spine.Unity.Playables;
using UnityEditor;
using UnityEngine.Timeline;

namespace Spine.Unity.Editor {

	[CustomEditor(typeof(SpineAnimationStateClip))]
	[CanEditMultipleObjects]
	public class SpineAnimationStateClipInspector : UnityEditor.Editor {

		protected SerializedProperty templateProp = null;

		protected class ClipInfo {
			public TimelineClip timelineClip;
			public float previousBlendInDuration = -1.0f;
			public float unblendedMixDuration = 0.2f;
		}

		protected ClipInfo[] clipInfo = null;

		public void OnEnable () {
			templateProp = serializedObject.FindProperty("template");
			System.Array.Resize(ref clipInfo, targets.Length);
			for (int i = 0; i < targets.Length; ++i) {
				SpineAnimationStateClip clip = (SpineAnimationStateClip)targets[i];
				clipInfo[i] = new ClipInfo();
				clipInfo[i].timelineClip = FindTimelineClip(clip);
			}
		}

		public override void OnInspectorGUI () {
			serializedObject.Update();
			EditorGUILayout.PropertyField(templateProp);

			for (int i = 0; i < targets.Length; ++i) {
				SpineAnimationStateClip targetClip = (SpineAnimationStateClip)targets[i];
				if (targetClip.template.useBlendDuration)
					AdjustMixDuration(targetClip, clipInfo[i]);
			}

			serializedObject.ApplyModifiedProperties();
		}

		protected void AdjustMixDuration (SpineAnimationStateClip targetClip, ClipInfo timelineClipInfo) {

			if (timelineClipInfo == null)
				return;

			TimelineClip timelineClip = timelineClipInfo.timelineClip;
			if (timelineClip == null)
				return;

			float blendInDur = System.Math.Max((float)timelineClip.blendInDuration, (float)timelineClip.easeInDuration);
			bool isBlendingNow = blendInDur > 0;
			bool wasBlendingBefore = timelineClipInfo.previousBlendInDuration > 0;

			if (isBlendingNow) {
				if (!wasBlendingBefore) {
					timelineClipInfo.unblendedMixDuration = targetClip.template.mixDuration;
				}
				targetClip.template.mixDuration = blendInDur;
				EditorUtility.SetDirty(targetClip);
			} else if (wasBlendingBefore) {
				targetClip.template.mixDuration = timelineClipInfo.unblendedMixDuration;
				EditorUtility.SetDirty(targetClip);
			}
			timelineClipInfo.previousBlendInDuration = blendInDur;
		}

		protected TimelineClip FindTimelineClip (SpineAnimationStateClip targetClip) {
			string assetPath = AssetDatabase.GetAssetPath(targetClip);
			TimelineAsset timeline = AssetDatabase.LoadAssetAtPath<TimelineAsset>(assetPath);
			foreach (TrackAsset track in timeline.GetOutputTracks()) {
				foreach (TimelineClip clip in track.GetClips()) {
					if (clip.asset.GetType() == typeof(SpineAnimationStateClip) && object.ReferenceEquals(clip.asset, targetClip)) {
						return clip;
					}
				}
			}
			return null;
		}

	}
}
