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

using System;

namespace Spine {

	/// <summary>Stores the setup pose and all of the stateless data for a skeleton.</summary>
	public class SkeletonData {
		internal string name;
		internal ExposedList<BoneData> bones = new ExposedList<BoneData>(); // Ordered parents first
		internal ExposedList<SlotData> slots = new ExposedList<SlotData>(); // Setup pose draw order.
		internal ExposedList<Skin> skins = new ExposedList<Skin>();
		internal Skin defaultSkin;
		internal ExposedList<EventData> events = new ExposedList<EventData>();
		internal ExposedList<Animation> animations = new ExposedList<Animation>();
		internal ExposedList<IConstraintData> constraints = new ExposedList<IConstraintData>();
		internal float x, y, width, height, referenceScale = 100;
		internal string version, hash;

		// Nonessential.
		internal float fps;
		internal string imagesPath, audioPath;

		/// <summary>The skeleton's name, which by default is the name of the skeleton data file when possible, or null when a name hasn't been
		/// set.</summary>
		public string Name { get { return name; } set { name = value; } }

		/// <summary>The skeleton's bones, sorted parent first. The root bone is always the first bone.</summary>
		public ExposedList<BoneData> Bones { get { return bones; } }

		/// <summary>The skeleton's slots in the setup pose draw order.</summary>
		public ExposedList<SlotData> Slots { get { return slots; } }

		/// <summary>All skins, including the default skin.</summary>
		public ExposedList<Skin> Skins { get { return skins; } set { skins = value; } }

		/// <summary>
		/// The skeleton's default skin.
		/// By default this skin contains all attachments that were not in a skin in Spine.
		/// </summary>
		/// <return>May be null.</return>
		public Skin DefaultSkin { get { return defaultSkin; } set { defaultSkin = value; } }

		/// <summary>The skeleton's events.</summary>
		public ExposedList<EventData> Events { get { return events; } set { events = value; } }
		/// <summary>The skeleton's animations.</summary>
		public ExposedList<Animation> Animations { get { return animations; } set { animations = value; } }
		/// <summary>The skeleton's constraints.</summary>
		public ExposedList<IConstraintData> Constraints { get { return constraints; } }
		/// <summary>The skeleton's transform constraints.</summary>

		public float X { get { return x; } set { x = value; } }
		public float Y { get { return y; } set { y = value; } }
		public float Width { get { return width; } set { width = value; } }
		public float Height { get { return height; } set { height = value; } }

		/// <summary> Baseline scale factor for applying distance-dependent effects on non-scalable properties, such as angle or scale. Default
		/// is 100.</summary>
		public float ReferenceScale { get { return referenceScale; } set { referenceScale = value; } }

		/// <summary>The Spine version used to export this data, or null.</summary>
		public string Version { get { return version; } set { version = value; } }

		/// <summary>The skeleton data hash. This value will change if any of the skeleton data has changed.
		/// May be null.</summary>
		public string Hash { get { return hash; } set { hash = value; } }

		/// <summary>The path to the images folder as defined in Spine, or null if nonessential data was not exported.</summary>
		public string ImagesPath { get { return imagesPath; } set { imagesPath = value; } }

		/// <summary>The path to the audio folder as defined in Spine, or null if nonessential data was not exported.</summary>
		public string AudioPath { get { return audioPath; } set { audioPath = value; } }

		/// <summary>The dopesheet FPS in Spine, or zero if nonessential data was not exported.</summary>
		public float Fps { get { return fps; } set { fps = value; } }

		// --- Bones
		/// <summary>
		/// Finds a bone by comparing each bone's name.
		/// It is more efficient to cache the results of this method than to call it multiple times.</summary>
		/// <returns>May be null.</returns>
		public BoneData FindBone (string boneName) {
			if (boneName == null) throw new ArgumentNullException("boneName", "boneName cannot be null.");
			BoneData[] bones = this.bones.Items;
			for (int i = 0, n = this.bones.Count; i < n; i++) {
				BoneData bone = bones[i];
				if (bone.name == boneName) return bone;
			}
			return null;
		}

		// --- Slots
		/// <returns>May be null.</returns>
		public SlotData FindSlot (string slotName) {
			if (slotName == null) throw new ArgumentNullException("slotName", "slotName cannot be null.");
			SlotData[] slots = this.slots.Items;
			for (int i = 0, n = this.slots.Count; i < n; i++) {
				SlotData slot = slots[i];
				if (slot.name == slotName) return slot;
			}
			return null;
		}

		// --- Skins
		/// <returns>May be null.</returns>
		public Skin FindSkin (string skinName) {
			if (skinName == null) throw new ArgumentNullException("skinName", "skinName cannot be null.");
			foreach (Skin skin in skins)
				if (skin.name == skinName) return skin;
			return null;
		}

		// --- Events
		/// <returns>May be null.</returns>
		public EventData FindEvent (string eventDataName) {
			if (eventDataName == null) throw new ArgumentNullException("eventDataName", "eventDataName cannot be null.");
			foreach (EventData eventData in events)
				if (eventData.name == eventDataName) return eventData;
			return null;
		}

		// --- Animations
		/// <summary>
		/// <para>Collects animations used by <see cref="SliderData">slider constraints</see>.</para>
		/// <para>Slider animations are designed to be applied by slider constraints rather than on their own. Applications that have a user
		/// choose an animation may want to exclude them.
		/// </para></summary>
		public ExposedList<Animation> FindSliderAnimations (ExposedList<Animation> animations) {
			IConstraintData[] constraints = this.constraints.Items;
			for (int i = 0, n = this.constraints.Count; i < n; i++) {
				SliderData data = constraints[i] as SliderData;
				if (data != null && data.animation != null)
					animations.Add(data.animation);
			}
			return animations;
		}

		/// <summary>
		/// Finds an animation by comparing each animation's name. It is more efficient to cache the results of this method than to
		/// call it multiple times.</summary>
		/// <returns>May be null.</returns>
		public Animation FindAnimation (string animationName) {
			if (animationName == null) throw new ArgumentNullException("animationName", "animationName cannot be null.");
			Animation[] animations = this.animations.Items;
			for (int i = 0, n = this.animations.Count; i < n; i++) {
				Animation animation = animations[i];
				if (animation.name == animationName) return animation;
			}
			return null;
		}

		// --- Constraints
		/// <summary>Finds a constraint of the specified type by comparing each constraint's name. It is more efficient to cache the
		/// results of this method than to call it multiple times.</summary>
		/// <returns>May be null.</returns>
		public T FindConstraint<T> (String constraintName) where T : class, IConstraintData {
			if (constraintName == null) throw new ArgumentNullException("constraintName", "constraintName cannot be null.");
			IConstraintData[] constraints = this.constraints.Items;
			for (int i = 0, n = this.constraints.Count; i < n; i++) {
				T constraint = constraints[i] as T;
				if (constraint != null && constraint.Name.Equals(constraintName)) return constraint;
			}
			return null;
		}

		override public string ToString () {
			return name ?? base.ToString();
		}
	}
}
