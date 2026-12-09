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

package com.esotericsoftware.spine.utils;

import com.esotericsoftware.spine.*;
import com.esotericsoftware.spine.Animation.*;
import com.esotericsoftware.spine.AnimationState.*;
import com.esotericsoftware.spine.BoneData.Inherit;
import com.esotericsoftware.spine.Skin.SkinEntry;
import com.esotericsoftware.spine.PathConstraintData.*;
import com.esotericsoftware.spine.RangeConstraintData.*;
import com.esotericsoftware.spine.TransformConstraintData.*;
import com.esotericsoftware.spine.attachments.*;
import com.esotericsoftware.spine.vector.*;
import com.badlogic.gdx.graphics.Color;
import com.badlogic.gdx.graphics.g2d.TextureRegion;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.IntArray;
import com.badlogic.gdx.utils.FloatArray;

import java.util.Locale;
import java.util.Map;
import java.util.HashMap;

public class SkeletonSerializer {
	private final Map<Object, String> visitedObjects = new HashMap<>();
	private int nextId = 1;
	private JsonWriter json;

	public String serializeSkeletonData (SkeletonData data) {
		visitedObjects.clear();
		nextId = 1;
		json = new JsonWriter();
		writeSkeletonData(data);
		json.close();
		return json.getString();
	}

	public String serializeSkeleton (Skeleton skeleton) {
		visitedObjects.clear();
		nextId = 1;
		json = new JsonWriter();
		writeSkeleton(skeleton);
		json.close();
		return json.getString();
	}

	public String serializeAnimationState (AnimationState state) {
		visitedObjects.clear();
		nextId = 1;
		json = new JsonWriter();
		writeAnimationState(state);
		json.close();
		return json.getString();
	}

	private void writeAnimation (Animation obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<Animation-" + obj.getName() + ">" : "<Animation-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Animation");

		json.writeName("timelines");
		json.writeArrayStart();
		for (Timeline item : obj.getTimelines()) {
			if (item == null)
				json.writeNull();
			else
				writeTimeline(item);
		}
		json.writeArrayEnd();

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeObjectEnd();
	}

	private void writeAttachmentTimeline (Animation.AttachmentTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<AttachmentTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("AttachmentTimeline");

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachmentNames");
		json.writeArrayStart();
		for (String item : obj.getAttachmentNames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeDeformTimeline (Animation.DeformTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<DeformTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("DeformTimeline");

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeVertexAttachment(obj.getAttachment());

		json.writeName("vertices");
		json.writeArrayStart();
		for (float[] nestedArray : obj.getVertices()) {
			if (nestedArray == null) {
				json.writeNull();
			} else {
				json.writeArrayStart();
				for (float elem : nestedArray) {
					json.writeValue(elem);
				}
				json.writeArrayEnd();
			}
		}
		json.writeArrayEnd();

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeDrawOrderFolderTimeline (Animation.DrawOrderFolderTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<DrawOrderFolderTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("DrawOrderFolderTimeline");

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("slots");
		json.writeArrayStart();
		for (int item : obj.getSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("drawOrders");
		json.writeArrayStart();
		for (int[] nestedArray : obj.getDrawOrders()) {
			if (nestedArray == null) {
				json.writeNull();
			} else {
				json.writeArrayStart();
				for (int elem : nestedArray) {
					json.writeValue(elem);
				}
				json.writeArrayEnd();
			}
		}
		json.writeArrayEnd();

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeDrawOrderTimeline (Animation.DrawOrderTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<DrawOrderTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("DrawOrderTimeline");

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("drawOrders");
		json.writeArrayStart();
		for (int[] nestedArray : obj.getDrawOrders()) {
			if (nestedArray == null) {
				json.writeNull();
			} else {
				json.writeArrayStart();
				for (int elem : nestedArray) {
					json.writeValue(elem);
				}
				json.writeArrayEnd();
			}
		}
		json.writeArrayEnd();

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeEventTimeline (Animation.EventTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<EventTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("EventTimeline");

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("events");
		json.writeArrayStart();
		for (Event item : obj.getEvents()) {
			if (item == null)
				json.writeNull();
			else
				writeEvent(item);
		}
		json.writeArrayEnd();

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupAlphaTimeline (Animation.GroupAlphaTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupAlphaTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupAlphaTimeline");

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupBlendTimeline (Animation.GroupBlendTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupBlendTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupBlendTimeline");

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupClipTimeline (Animation.GroupClipTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupClipTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupClipTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupRGB2Timeline (Animation.GroupRGB2Timeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupRGB2Timeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupRGB2Timeline");

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupRGBA2Timeline (Animation.GroupRGBA2Timeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupRGBA2Timeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupRGBA2Timeline");

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupRGBATimeline (Animation.GroupRGBATimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupRGBATimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupRGBATimeline");

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeGroupRGBTimeline (Animation.GroupRGBTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupRGBTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupRGBTimeline");

		json.writeName("groupIndex");
		json.writeValue(obj.getGroupIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeIkConstraintTimeline (Animation.IkConstraintTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<IkConstraintTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("IkConstraintTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeInheritTimeline (Animation.InheritTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<InheritTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("InheritTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePathConstraintMixTimeline (Animation.PathConstraintMixTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PathConstraintMixTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathConstraintMixTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePathConstraintPositionTimeline (Animation.PathConstraintPositionTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PathConstraintPositionTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathConstraintPositionTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePathConstraintSpacingTimeline (Animation.PathConstraintSpacingTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PathConstraintSpacingTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathConstraintSpacingTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintDampingTimeline (Animation.PhysicsConstraintDampingTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintDampingTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintDampingTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintGravityTimeline (Animation.PhysicsConstraintGravityTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintGravityTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintGravityTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintInertiaTimeline (Animation.PhysicsConstraintInertiaTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintInertiaTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintInertiaTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintMassTimeline (Animation.PhysicsConstraintMassTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintMassTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintMassTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintMixTimeline (Animation.PhysicsConstraintMixTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintMixTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintMixTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintResetTimeline (Animation.PhysicsConstraintResetTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintResetTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintResetTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintStrengthTimeline (Animation.PhysicsConstraintStrengthTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintStrengthTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintStrengthTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintWindTimeline (Animation.PhysicsConstraintWindTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintWindTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintWindTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeRangeConstraintMixTimeline (Animation.RangeConstraintMixTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<RangeConstraintMixTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RangeConstraintMixTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeRangeConstraintTimeline (Animation.RangeConstraintTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<RangeConstraintTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RangeConstraintTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeRotateTimeline (Animation.RotateTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<RotateTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RotateTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeScaleTimeline (Animation.ScaleTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ScaleTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ScaleTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeScaleXTimeline (Animation.ScaleXTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ScaleXTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ScaleXTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeScaleYTimeline (Animation.ScaleYTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ScaleYTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ScaleYTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeScissorTimeline (Animation.ScissorTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ScissorTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ScissorTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeScissorAttachment(obj.getAttachment());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSequenceTimeline (Animation.SequenceTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SequenceTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SequenceTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeAttachment(obj.getAttachment());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeShearTimeline (Animation.ShearTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ShearTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ShearTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeShearXTimeline (Animation.ShearXTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ShearXTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ShearXTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeShearYTimeline (Animation.ShearYTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ShearYTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ShearYTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSliderMixTimeline (Animation.SliderMixTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SliderMixTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SliderMixTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSliderTimeline (Animation.SliderTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SliderTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SliderTimeline");

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSlotAlphaTimeline (Animation.SlotAlphaTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotAlphaTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotAlphaTimeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSlotBlendTimeline (Animation.SlotBlendTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotBlendTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotBlendTimeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSlotRGB2Timeline (Animation.SlotRGB2Timeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotRGB2Timeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotRGB2Timeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSlotRGBA2Timeline (Animation.SlotRGBA2Timeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotRGBA2Timeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotRGBA2Timeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSlotRGBATimeline (Animation.SlotRGBATimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotRGBATimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotRGBATimeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeSlotRGBTimeline (Animation.SlotRGBTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotRGBTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotRGBTimeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeStyleArrayTimeline (Animation.StyleArrayTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<StyleArrayTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("StyleArrayTimeline");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeShapeAttachment(obj.getAttachment());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("count");
		json.writeValue(obj.getCount());

		json.writeName("values");
		json.writeArrayStart();
		for (float[] nestedArray : obj.getValues()) {
			if (nestedArray == null) {
				json.writeNull();
			} else {
				json.writeArrayStart();
				for (float elem : nestedArray) {
					json.writeValue(elem);
				}
				json.writeArrayEnd();
			}
		}
		json.writeArrayEnd();

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeStyleBoolTimeline (Animation.StyleBoolTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<StyleBoolTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("StyleBoolTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeShapeAttachment(obj.getAttachment());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeStyleColorTimeline (Animation.StyleColorTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<StyleColorTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("StyleColorTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeShapeAttachment(obj.getAttachment());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeStyleSequenceTimeline (Animation.StyleSequenceTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<StyleSequenceTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("StyleSequenceTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeShapeAttachment(obj.getAttachment());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeStyleTimeline1 (Animation.StyleTimeline1 obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<StyleTimeline1-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("StyleTimeline1");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("attachment");
		writeShapeAttachment(obj.getAttachment());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeTimeline (Animation.Timeline obj) {
		if (obj instanceof Animation.AttachmentTimeline) {
			writeAttachmentTimeline((Animation.AttachmentTimeline)obj);
		} else if (obj instanceof Animation.DeformTimeline) {
			writeDeformTimeline((Animation.DeformTimeline)obj);
		} else if (obj instanceof Animation.DrawOrderFolderTimeline) {
			writeDrawOrderFolderTimeline((Animation.DrawOrderFolderTimeline)obj);
		} else if (obj instanceof Animation.DrawOrderTimeline) {
			writeDrawOrderTimeline((Animation.DrawOrderTimeline)obj);
		} else if (obj instanceof Animation.EventTimeline) {
			writeEventTimeline((Animation.EventTimeline)obj);
		} else if (obj instanceof Animation.GroupAlphaTimeline) {
			writeGroupAlphaTimeline((Animation.GroupAlphaTimeline)obj);
		} else if (obj instanceof Animation.GroupBlendTimeline) {
			writeGroupBlendTimeline((Animation.GroupBlendTimeline)obj);
		} else if (obj instanceof Animation.GroupClipTimeline) {
			writeGroupClipTimeline((Animation.GroupClipTimeline)obj);
		} else if (obj instanceof Animation.GroupRGB2Timeline) {
			writeGroupRGB2Timeline((Animation.GroupRGB2Timeline)obj);
		} else if (obj instanceof Animation.GroupRGBA2Timeline) {
			writeGroupRGBA2Timeline((Animation.GroupRGBA2Timeline)obj);
		} else if (obj instanceof Animation.GroupRGBATimeline) {
			writeGroupRGBATimeline((Animation.GroupRGBATimeline)obj);
		} else if (obj instanceof Animation.GroupRGBTimeline) {
			writeGroupRGBTimeline((Animation.GroupRGBTimeline)obj);
		} else if (obj instanceof Animation.IkConstraintTimeline) {
			writeIkConstraintTimeline((Animation.IkConstraintTimeline)obj);
		} else if (obj instanceof Animation.InheritTimeline) {
			writeInheritTimeline((Animation.InheritTimeline)obj);
		} else if (obj instanceof Animation.PathConstraintMixTimeline) {
			writePathConstraintMixTimeline((Animation.PathConstraintMixTimeline)obj);
		} else if (obj instanceof Animation.PathConstraintPositionTimeline) {
			writePathConstraintPositionTimeline((Animation.PathConstraintPositionTimeline)obj);
		} else if (obj instanceof Animation.PathConstraintSpacingTimeline) {
			writePathConstraintSpacingTimeline((Animation.PathConstraintSpacingTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintDampingTimeline) {
			writePhysicsConstraintDampingTimeline((Animation.PhysicsConstraintDampingTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintGravityTimeline) {
			writePhysicsConstraintGravityTimeline((Animation.PhysicsConstraintGravityTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintInertiaTimeline) {
			writePhysicsConstraintInertiaTimeline((Animation.PhysicsConstraintInertiaTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintMassTimeline) {
			writePhysicsConstraintMassTimeline((Animation.PhysicsConstraintMassTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintMixTimeline) {
			writePhysicsConstraintMixTimeline((Animation.PhysicsConstraintMixTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintResetTimeline) {
			writePhysicsConstraintResetTimeline((Animation.PhysicsConstraintResetTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintStrengthTimeline) {
			writePhysicsConstraintStrengthTimeline((Animation.PhysicsConstraintStrengthTimeline)obj);
		} else if (obj instanceof Animation.PhysicsConstraintWindTimeline) {
			writePhysicsConstraintWindTimeline((Animation.PhysicsConstraintWindTimeline)obj);
		} else if (obj instanceof Animation.RangeConstraintMixTimeline) {
			writeRangeConstraintMixTimeline((Animation.RangeConstraintMixTimeline)obj);
		} else if (obj instanceof Animation.RangeConstraintTimeline) {
			writeRangeConstraintTimeline((Animation.RangeConstraintTimeline)obj);
		} else if (obj instanceof Animation.RotateTimeline) {
			writeRotateTimeline((Animation.RotateTimeline)obj);
		} else if (obj instanceof Animation.ScaleTimeline) {
			writeScaleTimeline((Animation.ScaleTimeline)obj);
		} else if (obj instanceof Animation.ScaleXTimeline) {
			writeScaleXTimeline((Animation.ScaleXTimeline)obj);
		} else if (obj instanceof Animation.ScaleYTimeline) {
			writeScaleYTimeline((Animation.ScaleYTimeline)obj);
		} else if (obj instanceof Animation.ScissorTimeline) {
			writeScissorTimeline((Animation.ScissorTimeline)obj);
		} else if (obj instanceof Animation.SequenceTimeline) {
			writeSequenceTimeline((Animation.SequenceTimeline)obj);
		} else if (obj instanceof Animation.ShearTimeline) {
			writeShearTimeline((Animation.ShearTimeline)obj);
		} else if (obj instanceof Animation.ShearXTimeline) {
			writeShearXTimeline((Animation.ShearXTimeline)obj);
		} else if (obj instanceof Animation.ShearYTimeline) {
			writeShearYTimeline((Animation.ShearYTimeline)obj);
		} else if (obj instanceof Animation.SliderMixTimeline) {
			writeSliderMixTimeline((Animation.SliderMixTimeline)obj);
		} else if (obj instanceof Animation.SliderTimeline) {
			writeSliderTimeline((Animation.SliderTimeline)obj);
		} else if (obj instanceof Animation.SlotAlphaTimeline) {
			writeSlotAlphaTimeline((Animation.SlotAlphaTimeline)obj);
		} else if (obj instanceof Animation.SlotBlendTimeline) {
			writeSlotBlendTimeline((Animation.SlotBlendTimeline)obj);
		} else if (obj instanceof Animation.SlotRGB2Timeline) {
			writeSlotRGB2Timeline((Animation.SlotRGB2Timeline)obj);
		} else if (obj instanceof Animation.SlotRGBA2Timeline) {
			writeSlotRGBA2Timeline((Animation.SlotRGBA2Timeline)obj);
		} else if (obj instanceof Animation.SlotRGBATimeline) {
			writeSlotRGBATimeline((Animation.SlotRGBATimeline)obj);
		} else if (obj instanceof Animation.SlotRGBTimeline) {
			writeSlotRGBTimeline((Animation.SlotRGBTimeline)obj);
		} else if (obj instanceof Animation.StyleArrayTimeline) {
			writeStyleArrayTimeline((Animation.StyleArrayTimeline)obj);
		} else if (obj instanceof Animation.StyleBoolTimeline) {
			writeStyleBoolTimeline((Animation.StyleBoolTimeline)obj);
		} else if (obj instanceof Animation.StyleColorTimeline) {
			writeStyleColorTimeline((Animation.StyleColorTimeline)obj);
		} else if (obj instanceof Animation.StyleSequenceTimeline) {
			writeStyleSequenceTimeline((Animation.StyleSequenceTimeline)obj);
		} else if (obj instanceof Animation.StyleTimeline1) {
			writeStyleTimeline1((Animation.StyleTimeline1)obj);
		} else if (obj instanceof Animation.TransformConstraintTimeline) {
			writeTransformConstraintTimeline((Animation.TransformConstraintTimeline)obj);
		} else if (obj instanceof Animation.TranslateTimeline) {
			writeTranslateTimeline((Animation.TranslateTimeline)obj);
		} else if (obj instanceof Animation.TranslateXTimeline) {
			writeTranslateXTimeline((Animation.TranslateXTimeline)obj);
		} else if (obj instanceof Animation.TranslateYTimeline) {
			writeTranslateYTimeline((Animation.TranslateYTimeline)obj);
		} else {
			throw new RuntimeException("Unknown Timeline type: " + obj.getClass().getName());
		}
	}

	private void writeTransformConstraintTimeline (Animation.TransformConstraintTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TransformConstraintTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TransformConstraintTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("constraintIndex");
		json.writeValue(obj.getConstraintIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeTranslateTimeline (Animation.TranslateTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TranslateTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TranslateTimeline");

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeTranslateXTimeline (Animation.TranslateXTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TranslateXTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TranslateXTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeTranslateYTimeline (Animation.TranslateYTimeline obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TranslateYTimeline-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TranslateYTimeline");

		json.writeName("boneIndex");
		json.writeValue(obj.getBoneIndex());

		json.writeName("frameEntries");
		json.writeValue(obj.getFrameEntries());

		json.writeName("propertyIds");
		json.writeArrayStart();
		for (long item : obj.getPropertyIds()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frames");
		json.writeArrayStart();
		for (float item : obj.getFrames()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("frameCount");
		json.writeValue(obj.getFrameCount());

		json.writeName("duration");
		json.writeValue(obj.getDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("instant");
		json.writeValue(obj.getInstant());

		json.writeObjectEnd();
	}

	private void writeAnimationState (AnimationState obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<AnimationState-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("AnimationState");

		json.writeName("timeScale");
		json.writeValue(obj.getTimeScale());

		json.writeName("data");
		writeAnimationStateData(obj.getData());

		json.writeName("tracks");
		json.writeArrayStart();
		for (TrackEntry item : obj.getTracks()) {
			if (item == null)
				json.writeNull();
			else
				writeTrackEntry(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeTrackEntry (AnimationState.TrackEntry obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TrackEntry-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TrackEntry");

		json.writeName("trackIndex");
		json.writeValue(obj.getTrackIndex());

		json.writeName("animation");
		writeAnimation(obj.getAnimation());

		json.writeName("loop");
		json.writeValue(obj.getLoop());

		json.writeName("delay");
		json.writeValue(obj.getDelay());

		json.writeName("trackTime");
		json.writeValue(obj.getTrackTime());

		json.writeName("trackEnd");
		json.writeValue(obj.getTrackEnd());

		json.writeName("trackComplete");
		json.writeValue(obj.getTrackComplete());

		json.writeName("animationStart");
		json.writeValue(obj.getAnimationStart());

		json.writeName("animationEnd");
		json.writeValue(obj.getAnimationEnd());

		json.writeName("animationLast");
		json.writeValue(obj.getAnimationLast());

		json.writeName("animationTime");
		json.writeValue(obj.getAnimationTime());

		json.writeName("timeScale");
		json.writeValue(obj.getTimeScale());

		json.writeName("alpha");
		json.writeValue(obj.getAlpha());

		json.writeName("eventThreshold");
		json.writeValue(obj.getEventThreshold());

		json.writeName("alphaAttachmentThreshold");
		json.writeValue(obj.getAlphaAttachmentThreshold());

		json.writeName("mixAttachmentThreshold");
		json.writeValue(obj.getMixAttachmentThreshold());

		json.writeName("mixDrawOrderThreshold");
		json.writeValue(obj.getMixDrawOrderThreshold());

		json.writeName("next");
		if (obj.getNext() == null) {
			json.writeNull();
		} else {
			writeTrackEntry(obj.getNext());
		}

		json.writeName("previous");
		if (obj.getPrevious() == null) {
			json.writeNull();
		} else {
			writeTrackEntry(obj.getPrevious());
		}

		json.writeName("wasApplied");
		json.writeValue(obj.wasApplied());

		json.writeName("nextReady");
		json.writeValue(obj.isNextReady());

		json.writeName("complete");
		json.writeValue(obj.isComplete());

		json.writeName("mixTime");
		json.writeValue(obj.getMixTime());

		json.writeName("mixDuration");
		json.writeValue(obj.getMixDuration());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("mixingFrom");
		if (obj.getMixingFrom() == null) {
			json.writeNull();
		} else {
			writeTrackEntry(obj.getMixingFrom());
		}

		json.writeName("mixingTo");
		if (obj.getMixingTo() == null) {
			json.writeNull();
		} else {
			writeTrackEntry(obj.getMixingTo());
		}

		json.writeName("shortestRotation");
		json.writeValue(obj.getShortestRotation());

		json.writeName("reverse");
		json.writeValue(obj.getReverse());

		json.writeName("emptyAnimation");
		json.writeValue(obj.isEmptyAnimation());

		json.writeObjectEnd();
	}

	private void writeAnimationStateData (AnimationStateData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<AnimationStateData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("AnimationStateData");

		json.writeName("skeletonData");
		writeSkeletonData(obj.getSkeletonData());

		json.writeName("defaultMix");
		json.writeValue(obj.getDefaultMix());

		json.writeObjectEnd();
	}

	private void writeAttachment (Attachment obj) {
		if (obj instanceof BoundingBoxAttachment) {
			writeBoundingBoxAttachment((BoundingBoxAttachment)obj);
		} else if (obj instanceof ClippingAttachment) {
			writeClippingAttachment((ClippingAttachment)obj);
		} else if (obj instanceof MeshAttachment) {
			writeMeshAttachment((MeshAttachment)obj);
		} else if (obj instanceof PathAttachment) {
			writePathAttachment((PathAttachment)obj);
		} else if (obj instanceof PointAttachment) {
			writePointAttachment((PointAttachment)obj);
		} else if (obj instanceof RegionAttachment) {
			writeRegionAttachment((RegionAttachment)obj);
		} else if (obj instanceof ScissorAttachment) {
			writeScissorAttachment((ScissorAttachment)obj);
		} else if (obj instanceof ShapeAttachment) {
			writeShapeAttachment((ShapeAttachment)obj);
		} else {
			throw new RuntimeException("Unknown Attachment type: " + obj.getClass().getName());
		}
	}

	private void writeBone (Bone obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Bone-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Bone");

		json.writeName("parent");
		if (obj.getParent() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getParent());
		}

		json.writeName("children");
		json.writeArrayStart();
		for (Bone item : obj.getChildren()) {
			if (item == null)
				json.writeNull();
			else
				writeBone(item);
		}
		json.writeArrayEnd();

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writeBoneData(obj.getData());

		json.writeName("pose");
		writeBonePose(obj.getPose());

		json.writeName("appliedPose");
		writeBonePose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeBoneData (BoneData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<BoneData-" + obj.getName() + ">" : "<BoneData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("BoneData");

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("index");
		json.writeValue(obj.getIndex());

		json.writeName("parent");
		if (obj.getParent() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getParent());
		}

		json.writeName("length");
		json.writeValue(obj.getLength());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("icon");
		json.writeValue(obj.getIcon());

		json.writeName("iconSize");
		json.writeValue(obj.getIconSize());

		json.writeName("iconRotation");
		json.writeValue(obj.getIconRotation());

		json.writeName("visible");
		json.writeValue(obj.getVisible());

		json.writeName("setupPose");
		writeBonePose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeBonePose (BonePose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<BonePose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("BonePose");

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("rotation");
		json.writeValue(obj.getRotation());

		json.writeName("scaleX");
		json.writeValue(obj.getScaleX());

		json.writeName("scaleY");
		json.writeValue(obj.getScaleY());

		json.writeName("shearX");
		json.writeValue(obj.getShearX());

		json.writeName("shearY");
		json.writeValue(obj.getShearY());

		json.writeName("inherit");
		json.writeValue(obj.getInherit().name());

		json.writeName("a");
		json.writeValue(obj.getA());

		json.writeName("b");
		json.writeValue(obj.getB());

		json.writeName("c");
		json.writeValue(obj.getC());

		json.writeName("d");
		json.writeValue(obj.getD());

		json.writeName("worldX");
		json.writeValue(obj.getWorldX());

		json.writeName("worldY");
		json.writeValue(obj.getWorldY());

		json.writeName("worldRotationX");
		json.writeValue(obj.getWorldRotationX());

		json.writeName("worldRotationY");
		json.writeValue(obj.getWorldRotationY());

		json.writeName("worldScaleX");
		json.writeValue(obj.getWorldScaleX());

		json.writeName("worldScaleY");
		json.writeValue(obj.getWorldScaleY());

		json.writeObjectEnd();
	}

	private void writeBoundingBoxAttachment (BoundingBoxAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<BoundingBoxAttachment-" + obj.getName() + ">"
			: "<BoundingBoxAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("BoundingBoxAttachment");

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("bones");
		if (obj.getBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("vertices");
		json.writeArrayStart();
		for (float item : obj.getVertices()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("worldVerticesLength");
		json.writeValue(obj.getWorldVerticesLength());

		json.writeName("weightedVertexCount");
		json.writeValue(obj.getWeightedVertexCount());

		json.writeName("unweightedVertexCount");
		json.writeValue(obj.getUnweightedVertexCount());

		json.writeName("deformLength");
		json.writeValue(obj.getDeformLength());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("setupBlock");
		if (obj.getSetupBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSetupBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeClippingAttachment (ClippingAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<ClippingAttachment-" + obj.getName() + ">"
			: "<ClippingAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ClippingAttachment");

		json.writeName("endSlot");
		if (obj.getEndSlot() == null) {
			json.writeNull();
		} else {
			writeSlotData(obj.getEndSlot());
		}

		json.writeName("convex");
		json.writeValue(obj.getConvex());

		json.writeName("inverse");
		json.writeValue(obj.getInverse());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("bones");
		if (obj.getBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("vertices");
		json.writeArrayStart();
		for (float item : obj.getVertices()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("worldVerticesLength");
		json.writeValue(obj.getWorldVerticesLength());

		json.writeName("weightedVertexCount");
		json.writeValue(obj.getWeightedVertexCount());

		json.writeName("unweightedVertexCount");
		json.writeValue(obj.getUnweightedVertexCount());

		json.writeName("deformLength");
		json.writeValue(obj.getDeformLength());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("setupBlock");
		if (obj.getSetupBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSetupBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeConstraint (Constraint obj) {
		if (obj instanceof IkConstraint) {
			writeIkConstraint((IkConstraint)obj);
		} else if (obj instanceof PathConstraint) {
			writePathConstraint((PathConstraint)obj);
		} else if (obj instanceof PhysicsConstraint) {
			writePhysicsConstraint((PhysicsConstraint)obj);
		} else if (obj instanceof RangeConstraint) {
			writeRangeConstraint((RangeConstraint)obj);
		} else if (obj instanceof Slider) {
			writeSlider((Slider)obj);
		} else if (obj instanceof TransformConstraint) {
			writeTransformConstraint((TransformConstraint)obj);
		} else {
			throw new RuntimeException("Unknown Constraint type: " + obj.getClass().getName());
		}
	}

	private void writeConstraintData (ConstraintData obj) {
		if (obj instanceof IkConstraintData) {
			writeIkConstraintData((IkConstraintData)obj);
		} else if (obj instanceof PathConstraintData) {
			writePathConstraintData((PathConstraintData)obj);
		} else if (obj instanceof PhysicsConstraintData) {
			writePhysicsConstraintData((PhysicsConstraintData)obj);
		} else if (obj instanceof RangeConstraintData) {
			writeRangeConstraintData((RangeConstraintData)obj);
		} else if (obj instanceof SliderData) {
			writeSliderData((SliderData)obj);
		} else if (obj instanceof TransformConstraintData) {
			writeTransformConstraintData((TransformConstraintData)obj);
		} else {
			throw new RuntimeException("Unknown ConstraintData type: " + obj.getClass().getName());
		}
	}

	private void writeDrawOrder (DrawOrder obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<DrawOrder-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("DrawOrder");

		json.writeName("pose");
		json.writeArrayStart();
		for (Slot item : obj.getPose()) {
			if (item == null)
				json.writeNull();
			else
				writeSlot(item);
		}
		json.writeArrayEnd();

		json.writeName("appliedPose");
		json.writeArrayStart();
		for (Slot item : obj.getAppliedPose()) {
			if (item == null)
				json.writeNull();
			else
				writeSlot(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeEvent (Event obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Event-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Event");

		json.writeName("int");
		json.writeValue(obj.getInt());

		json.writeName("float");
		json.writeValue(obj.getFloat());

		json.writeName("string");
		json.writeValue(obj.getString());

		json.writeName("volume");
		json.writeValue(obj.getVolume());

		json.writeName("balance");
		json.writeValue(obj.getBalance());

		json.writeName("time");
		json.writeValue(obj.getTime());

		json.writeName("data");
		writeEventData(obj.getData());

		json.writeObjectEnd();
	}

	private void writeEventData (EventData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<EventData-" + obj.getName() + ">" : "<EventData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("EventData");

		json.writeName("setupPose");
		writeEvent(obj.getSetupPose());

		json.writeName("audioPath");
		json.writeValue(obj.getAudioPath());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeObjectEnd();
	}

	private void writeFeather (Feather obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Feather-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Feather");

		json.writeName("strength");
		json.writeValue(obj.getStrength());

		json.writeName("inner");
		json.writeValue(obj.getInner());

		json.writeName("anchor");
		json.writeValue(obj.getAnchor());

		json.writeObjectEnd();
	}

	private void writeFill (Fill obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<Fill-" + obj.getName() + ">" : "<Fill-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Fill");

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("visible");
		json.writeValue(obj.getVisible());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("blend");
		if (obj.getBlend() == null) {
			json.writeNull();
		} else {
			json.writeValue(obj.getBlend().name());
		}

		json.writeName("gradient");
		if (obj.getGradient() == null) {
			json.writeNull();
		} else {
			writePaint(obj.getGradient());
		}

		json.writeName("texture");
		if (obj.getTexture() == null) {
			json.writeNull();
		} else {
			writePaint(obj.getTexture());
		}

		json.writeName("trim");
		if (obj.getTrim() == null) {
			json.writeNull();
		} else {
			writeTrim(obj.getTrim());
		}

		json.writeName("feather");
		if (obj.getFeather() == null) {
			json.writeNull();
		} else {
			writeFeather(obj.getFeather());
		}

		json.writeName("local");
		json.writeValue(obj.getLocal());

		json.writeName("contours");
		if (obj.getContours() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getContours()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("rotated");
		json.writeValue(obj.getRotated());

		json.writeName("bone");
		json.writeValue(obj.getBone());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("blockTrim");
		json.writeValue(obj.getBlockTrim());

		json.writeName("blockFeather");
		json.writeValue(obj.getBlockFeather());

		json.writeName("blockGradient");
		json.writeValue(obj.getBlockGradient());

		json.writeName("blockTexture");
		json.writeValue(obj.getBlockTexture());

		json.writeObjectEnd();
	}

	private void writeGroup (Group obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Group-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Group");

		json.writeName("data");
		writeGroupData(obj.getData());

		json.writeName("pose");
		writeGroupPose(obj.getPose());

		json.writeName("appliedPose");
		writeGroupPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeGroupData (GroupData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<GroupData-" + obj.getName() + ">" : "<GroupData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupData");

		json.writeName("index");
		json.writeValue(obj.getIndex());

		json.writeName("clipSlot");
		if (obj.getClipSlot() == null) {
			json.writeNull();
		} else {
			writeSlotData(obj.getClipSlot());
		}

		json.writeName("clipGroup");
		if (obj.getClipGroup() == null) {
			json.writeNull();
		} else {
			writeGroupData(obj.getClipGroup());
		}

		json.writeName("combine");
		json.writeValue(obj.getCombine());

		json.writeName("clipInverse");
		json.writeValue(obj.getClipInverse());

		json.writeName("clipLuminance");
		json.writeValue(obj.getClipLuminance());

		json.writeName("visible");
		json.writeValue(obj.getVisible());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writeGroupPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeGroupPose (GroupPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<GroupPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("GroupPose");

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("darkColor");
		if (obj.getDarkColor() == null) {
			json.writeNull();
		} else {
			writeColor(obj.getDarkColor());
		}

		json.writeName("clipThreshold");
		json.writeValue(obj.getClipThreshold());

		json.writeName("clipSoftness");
		json.writeValue(obj.getClipSoftness());

		json.writeName("blendMode");
		json.writeValue(obj.getBlendMode().name());

		json.writeName("blendFallback");
		json.writeValue(obj.getBlendFallback().name());

		json.writeName("blendSpill");
		json.writeValue(obj.getBlendSpill());

		json.writeName("blendAmount");
		json.writeValue(obj.getBlendAmount());

		json.writeObjectEnd();
	}

	private void writeIkConstraint (IkConstraint obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<IkConstraint-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("IkConstraint");

		json.writeName("bones");
		json.writeArrayStart();
		for (Bone item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBone(item);
		}
		json.writeArrayEnd();

		json.writeName("target");
		writeBone(obj.getTarget());

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writeIkConstraintData(obj.getData());

		json.writeName("pose");
		writeIkConstraintPose(obj.getPose());

		json.writeName("appliedPose");
		writeIkConstraintPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeIkConstraintData (IkConstraintData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<IkConstraintData-" + obj.getName() + ">"
			: "<IkConstraintData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("IkConstraintData");

		json.writeName("bones");
		json.writeArrayStart();
		for (BoneData item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBoneData(item);
		}
		json.writeArrayEnd();

		json.writeName("target");
		writeBoneData(obj.getTarget());

		json.writeName("scaleYMode");
		json.writeValue(obj.getScaleYMode().name());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writeIkConstraintPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeIkConstraintPose (IkConstraintPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<IkConstraintPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("IkConstraintPose");

		json.writeName("mix");
		json.writeValue(obj.getMix());

		json.writeName("softness");
		json.writeValue(obj.getSoftness());

		json.writeName("bendDirection");
		json.writeValue(obj.getBendDirection());

		json.writeName("compress");
		json.writeValue(obj.getCompress());

		json.writeName("stretch");
		json.writeValue(obj.getStretch());

		json.writeObjectEnd();
	}

	private void writeMeshAttachment (MeshAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<MeshAttachment-" + obj.getName() + ">" : "<MeshAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("MeshAttachment");

		json.writeName("regionUVs");
		json.writeArrayStart();
		for (float item : obj.getRegionUVs()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("triangles");
		json.writeArrayStart();
		for (short item : obj.getTriangles()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("hullLength");
		json.writeValue(obj.getHullLength());

		json.writeName("sequence");
		writeSequence(obj.getSequence());

		json.writeName("path");
		json.writeValue(obj.getPath());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("edges");
		if (obj.getEdges() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (short item : obj.getEdges()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("width");
		json.writeValue(obj.getWidth());

		json.writeName("height");
		json.writeValue(obj.getHeight());

		json.writeName("sourceMesh");
		if (obj.getSourceMesh() == null) {
			json.writeNull();
		} else {
			writeMeshAttachment(obj.getSourceMesh());
		}

		json.writeName("bones");
		if (obj.getBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("vertices");
		json.writeArrayStart();
		for (float item : obj.getVertices()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("worldVerticesLength");
		json.writeValue(obj.getWorldVerticesLength());

		json.writeName("weightedVertexCount");
		json.writeValue(obj.getWeightedVertexCount());

		json.writeName("unweightedVertexCount");
		json.writeValue(obj.getUnweightedVertexCount());

		json.writeName("deformLength");
		json.writeValue(obj.getDeformLength());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("setupBlock");
		if (obj.getSetupBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSetupBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writePaint (Paint obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Paint-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Paint");

		json.writeName("type");
		json.writeValue(obj.getType().name());

		json.writeName("tile");
		json.writeValue(obj.getTile().name());

		json.writeName("tileX");
		json.writeValue(obj.getTileX().name());

		json.writeName("tileY");
		json.writeValue(obj.getTileY().name());

		json.writeName("offset");
		json.writeValue(obj.getOffset());

		json.writeName("offsetX");
		json.writeValue(obj.getOffsetX());

		json.writeName("offsetY");
		json.writeValue(obj.getOffsetY());

		json.writeName("stops");
		json.writeArrayStart();
		for (float item : obj.getStops()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("anchor");
		json.writeValue(obj.getAnchor());

		json.writeName("path");
		json.writeValue(obj.getPath());

		json.writeName("sequence");
		if (obj.getSequence() == null) {
			json.writeNull();
		} else {
			writeSequence(obj.getSequence());
		}

		json.writeObjectEnd();
	}

	private void writePathAttachment (PathAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<PathAttachment-" + obj.getName() + ">" : "<PathAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathAttachment");

		json.writeName("closed");
		json.writeValue(obj.getClosed());

		json.writeName("constantSpeed");
		json.writeValue(obj.getConstantSpeed());

		json.writeName("influenceBones");
		if (obj.getInfluenceBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getInfluenceBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("lengths");
		json.writeArrayStart();
		for (float item : obj.getLengths()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("bones");
		if (obj.getBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("vertices");
		json.writeArrayStart();
		for (float item : obj.getVertices()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("worldVerticesLength");
		json.writeValue(obj.getWorldVerticesLength());

		json.writeName("weightedVertexCount");
		json.writeValue(obj.getWeightedVertexCount());

		json.writeName("unweightedVertexCount");
		json.writeValue(obj.getUnweightedVertexCount());

		json.writeName("deformLength");
		json.writeValue(obj.getDeformLength());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("setupBlock");
		if (obj.getSetupBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSetupBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writePathConstraint (PathConstraint obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PathConstraint-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathConstraint");

		json.writeName("bones");
		json.writeArrayStart();
		for (Bone item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBone(item);
		}
		json.writeArrayEnd();

		json.writeName("slot");
		writeSlot(obj.getSlot());

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writePathConstraintData(obj.getData());

		json.writeName("pose");
		writePathConstraintPose(obj.getPose());

		json.writeName("appliedPose");
		writePathConstraintPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writePathConstraintData (PathConstraintData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<PathConstraintData-" + obj.getName() + ">"
			: "<PathConstraintData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathConstraintData");

		json.writeName("bones");
		json.writeArrayStart();
		for (BoneData item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBoneData(item);
		}
		json.writeArrayEnd();

		json.writeName("slot");
		writeSlotData(obj.getSlot());

		json.writeName("positionMode");
		json.writeValue(obj.getPositionMode().name());

		json.writeName("spacingMode");
		json.writeValue(obj.getSpacingMode().name());

		json.writeName("rotateMode");
		json.writeValue(obj.getRotateMode().name());

		json.writeName("offsetRotation");
		json.writeValue(obj.getOffsetRotation());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writePathConstraintPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writePathConstraintPose (PathConstraintPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PathConstraintPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PathConstraintPose");

		json.writeName("position");
		json.writeValue(obj.getPosition());

		json.writeName("spacing");
		json.writeValue(obj.getSpacing());

		json.writeName("mixRotate");
		json.writeValue(obj.getMixRotate());

		json.writeName("mixX");
		json.writeValue(obj.getMixX());

		json.writeName("mixY");
		json.writeValue(obj.getMixY());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraint (PhysicsConstraint obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraint-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraint");

		json.writeName("bone");
		writeBone(obj.getBone());

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writePhysicsConstraintData(obj.getData());

		json.writeName("pose");
		writePhysicsConstraintPose(obj.getPose());

		json.writeName("appliedPose");
		writePhysicsConstraintPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintData (PhysicsConstraintData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<PhysicsConstraintData-" + obj.getName() + ">"
			: "<PhysicsConstraintData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintData");

		json.writeName("bone");
		writeBoneData(obj.getBone());

		json.writeName("step");
		json.writeValue(obj.getStep());

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("rotate");
		json.writeValue(obj.getRotate());

		json.writeName("scaleX");
		json.writeValue(obj.getScaleX());

		json.writeName("shearX");
		json.writeValue(obj.getShearX());

		json.writeName("limit");
		json.writeValue(obj.getLimit());

		json.writeName("scaleYMode");
		json.writeValue(obj.getScaleYMode().name());

		json.writeName("inertiaGlobal");
		json.writeValue(obj.getInertiaGlobal());

		json.writeName("strengthGlobal");
		json.writeValue(obj.getStrengthGlobal());

		json.writeName("dampingGlobal");
		json.writeValue(obj.getDampingGlobal());

		json.writeName("massGlobal");
		json.writeValue(obj.getMassGlobal());

		json.writeName("windGlobal");
		json.writeValue(obj.getWindGlobal());

		json.writeName("gravityGlobal");
		json.writeValue(obj.getGravityGlobal());

		json.writeName("mixGlobal");
		json.writeValue(obj.getMixGlobal());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writePhysicsConstraintPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writePhysicsConstraintPose (PhysicsConstraintPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<PhysicsConstraintPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PhysicsConstraintPose");

		json.writeName("inertia");
		json.writeValue(obj.getInertia());

		json.writeName("strength");
		json.writeValue(obj.getStrength());

		json.writeName("damping");
		json.writeValue(obj.getDamping());

		json.writeName("massInverse");
		json.writeValue(obj.getMassInverse());

		json.writeName("wind");
		json.writeValue(obj.getWind());

		json.writeName("gravity");
		json.writeValue(obj.getGravity());

		json.writeName("mix");
		json.writeValue(obj.getMix());

		json.writeObjectEnd();
	}

	private void writePointAttachment (PointAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<PointAttachment-" + obj.getName() + ">"
			: "<PointAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("PointAttachment");

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("rotation");
		json.writeValue(obj.getRotation());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("setupBlock");
		if (obj.getSetupBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSetupBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeRangeConstraint (RangeConstraint obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<RangeConstraint-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RangeConstraint");

		json.writeName("bones");
		json.writeArrayStart();
		for (Bone item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBone(item);
		}
		json.writeArrayEnd();

		json.writeName("relative");
		if (obj.getRelative() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getRelative());
		}

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writeRangeConstraintData(obj.getData());

		json.writeName("pose");
		writeRangeConstraintPose(obj.getPose());

		json.writeName("appliedPose");
		writeRangeConstraintPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeRangeConstraintData (RangeConstraintData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<RangeConstraintData-" + obj.getName() + ">"
			: "<RangeConstraintData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RangeConstraintData");

		json.writeName("bones");
		json.writeArrayStart();
		for (BoneData item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBoneData(item);
		}
		json.writeArrayEnd();

		json.writeName("relative");
		if (obj.getRelative() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getRelative());
		}

		json.writeName("local");
		json.writeValue(obj.getLocal());

		json.writeName("properties");
		json.writeArrayStart();
		for (RangeProperty item : obj.getProperties()) {
			json.writeValue(item == null ? null : item.name());
		}
		json.writeArrayEnd();

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writeRangeConstraintPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeRangeConstraintPose (RangeConstraintPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<RangeConstraintPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RangeConstraintPose");

		json.writeName("mix");
		json.writeValue(obj.getMix());

		json.writeName("softness");
		json.writeValue(obj.getSoftness());

		json.writeName("limits");
		json.writeArrayStart();
		for (float item : obj.getLimits()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeRegionAttachment (RegionAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<RegionAttachment-" + obj.getName() + ">"
			: "<RegionAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("RegionAttachment");

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("scaleX");
		json.writeValue(obj.getScaleX());

		json.writeName("scaleY");
		json.writeValue(obj.getScaleY());

		json.writeName("rotation");
		json.writeValue(obj.getRotation());

		json.writeName("width");
		json.writeValue(obj.getWidth());

		json.writeName("height");
		json.writeValue(obj.getHeight());

		json.writeName("sequence");
		writeSequence(obj.getSequence());

		json.writeName("path");
		json.writeValue(obj.getPath());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("setupBlock");
		if (obj.getSetupBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSetupBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeScissorAttachment (ScissorAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<ScissorAttachment-" + obj.getName() + ">"
			: "<ScissorAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ScissorAttachment");

		json.writeName("endSlot");
		if (obj.getEndSlot() == null) {
			json.writeNull();
		} else {
			writeSlotData(obj.getEndSlot());
		}

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("width");
		json.writeValue(obj.getWidth());

		json.writeName("height");
		json.writeValue(obj.getHeight());

		json.writeName("setupBlock");
		json.writeArrayStart();
		for (float item : obj.getSetupBlock()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeSequence (Sequence obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Sequence-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Sequence");

		json.writeName("regions");
		json.writeArrayStart();
		for (TextureRegion item : obj.getRegions()) {
			if (item == null)
				json.writeNull();
			else
				writeTextureRegion(item);
		}
		json.writeArrayEnd();

		json.writeName("start");
		json.writeValue(obj.getStart());

		json.writeName("digits");
		json.writeValue(obj.getDigits());

		json.writeName("setupIndex");
		json.writeValue(obj.getSetupIndex());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeShapeAttachment (ShapeAttachment obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<ShapeAttachment-" + obj.getName() + ">"
			: "<ShapeAttachment-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ShapeAttachment");

		json.writeName("version");
		json.writeValue(obj.getVersion());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("sourceShape");
		if (obj.getSourceShape() == null) {
			json.writeNull();
		} else {
			writeShapeAttachment(obj.getSourceShape());
		}

		json.writeName("styles");
		json.writeArrayStart();
		for (Style item : obj.getStyles()) {
			if (item == null)
				json.writeNull();
			else
				writeStyle(item);
		}
		json.writeArrayEnd();

		json.writeName("contours");
		json.writeArrayStart();
		for (int item : obj.getContours()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("controlLength");
		json.writeValue(obj.getControlLength());

		json.writeName("splitContours");
		if (obj.getSplitContours() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getSplitContours()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("setupBlock");
		json.writeArrayStart();
		for (float item : obj.getSetupBlock()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("rigidContours");
		if (obj.getRigidContours() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getRigidContours()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("rigidStyleCount");
		json.writeValue(obj.getRigidStyleCount());

		json.writeName("styleBlends");
		json.writeValue(obj.getStyleBlends());

		json.writeName("weightedOffsets");
		json.writeArrayStart();
		for (int item : obj.getWeightedOffsets()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("distinctBones");
		json.writeArrayStart();
		for (int item : obj.getDistinctBones()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("cubicContours");
		if (obj.getCubicContours() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getCubicContours()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("splits");
		if (obj.getSplits() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getSplits()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("cubicBones");
		if (obj.getCubicBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getCubicBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("cubicVertices");
		if (obj.getCubicVertices() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getCubicVertices()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("cubicWeightedVertexCount");
		json.writeValue(obj.getCubicWeightedVertexCount());

		json.writeName("bones");
		if (obj.getBones() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getBones()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("vertices");
		json.writeArrayStart();
		for (float item : obj.getVertices()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("worldVerticesLength");
		json.writeValue(obj.getWorldVerticesLength());

		json.writeName("weightedVertexCount");
		json.writeValue(obj.getWeightedVertexCount());

		json.writeName("unweightedVertexCount");
		json.writeValue(obj.getUnweightedVertexCount());

		json.writeName("deformLength");
		json.writeValue(obj.getDeformLength());

		json.writeName("groups");
		if (obj.getGroups() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (GroupData item : obj.getGroups()) {
				if (item == null)
					json.writeNull();
				else
					writeGroupData(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("timelineAttachment");
		if (obj.getTimelineAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getTimelineAttachment());
		}

		json.writeName("timelineSlots");
		json.writeArrayStart();
		for (int item : obj.getTimelineSlots()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("id");
		json.writeValue(obj.getId());

		json.writeObjectEnd();
	}

	private void writeSkeleton (Skeleton obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Skeleton-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Skeleton");

		json.writeName("data");
		writeSkeletonData(obj.getData());

		json.writeName("bones");
		json.writeArrayStart();
		for (Bone item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBone(item);
		}
		json.writeArrayEnd();

		json.writeName("rootBone");
		writeBone(obj.getRootBone());

		json.writeName("groups");
		json.writeArrayStart();
		for (Group item : obj.getGroups()) {
			if (item == null)
				json.writeNull();
			else
				writeGroup(item);
		}
		json.writeArrayEnd();

		json.writeName("slots");
		json.writeArrayStart();
		for (Slot item : obj.getSlots()) {
			if (item == null)
				json.writeNull();
			else
				writeSlot(item);
		}
		json.writeArrayEnd();

		json.writeName("drawOrder");
		writeDrawOrder(obj.getDrawOrder());

		json.writeName("skin");
		if (obj.getSkin() == null) {
			json.writeNull();
		} else {
			writeSkin(obj.getSkin());
		}

		json.writeName("constraints");
		json.writeArrayStart();
		for (Constraint item : obj.getConstraints()) {
			if (item == null)
				json.writeNull();
			else
				writeConstraint(item);
		}
		json.writeArrayEnd();

		json.writeName("physicsConstraints");
		json.writeArrayStart();
		for (PhysicsConstraint item : obj.getPhysicsConstraints()) {
			if (item == null)
				json.writeNull();
			else
				writePhysicsConstraint(item);
		}
		json.writeArrayEnd();

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("scaleX");
		json.writeValue(obj.getScaleX());

		json.writeName("scaleY");
		json.writeValue(obj.getScaleY());

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("windX");
		json.writeValue(obj.getWindX());

		json.writeName("windY");
		json.writeValue(obj.getWindY());

		json.writeName("gravityX");
		json.writeValue(obj.getGravityX());

		json.writeName("gravityY");
		json.writeValue(obj.getGravityY());

		json.writeName("time");
		json.writeValue(obj.getTime());

		json.writeObjectEnd();
	}

	private void writeSkeletonData (SkeletonData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<SkeletonData-" + obj.getName() + ">" : "<SkeletonData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SkeletonData");

		json.writeName("bones");
		json.writeArrayStart();
		for (BoneData item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBoneData(item);
		}
		json.writeArrayEnd();

		json.writeName("groups");
		json.writeArrayStart();
		for (GroupData item : obj.getGroups()) {
			if (item == null)
				json.writeNull();
			else
				writeGroupData(item);
		}
		json.writeArrayEnd();

		json.writeName("slots");
		json.writeArrayStart();
		for (SlotData item : obj.getSlots()) {
			if (item == null)
				json.writeNull();
			else
				writeSlotData(item);
		}
		json.writeArrayEnd();

		json.writeName("defaultSkin");
		if (obj.getDefaultSkin() == null) {
			json.writeNull();
		} else {
			writeSkin(obj.getDefaultSkin());
		}

		json.writeName("skins");
		json.writeArrayStart();
		for (Skin item : obj.getSkins()) {
			if (item == null)
				json.writeNull();
			else
				writeSkin(item);
		}
		json.writeArrayEnd();

		json.writeName("events");
		json.writeArrayStart();
		for (EventData item : obj.getEvents()) {
			if (item == null)
				json.writeNull();
			else
				writeEventData(item);
		}
		json.writeArrayEnd();

		json.writeName("animations");
		json.writeArrayStart();
		for (Animation item : obj.getAnimations()) {
			if (item == null)
				json.writeNull();
			else
				writeAnimation(item);
		}
		json.writeArrayEnd();

		json.writeName("constraints");
		json.writeArrayStart();
		for (ConstraintData item : obj.getConstraints()) {
			if (item == null)
				json.writeNull();
			else
				writeConstraintData(item);
		}
		json.writeArrayEnd();

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("x");
		json.writeValue(obj.getX());

		json.writeName("y");
		json.writeValue(obj.getY());

		json.writeName("width");
		json.writeValue(obj.getWidth());

		json.writeName("height");
		json.writeValue(obj.getHeight());

		json.writeName("referenceScale");
		json.writeValue(obj.getReferenceScale());

		json.writeName("version");
		json.writeValue(obj.getVersion());

		json.writeName("hash");
		json.writeValue(obj.getHash());

		json.writeName("imagesPath");
		json.writeValue(obj.getImagesPath());

		json.writeName("audioPath");
		json.writeValue(obj.getAudioPath());

		json.writeName("fps");
		json.writeValue(obj.getFps());

		json.writeObjectEnd();
	}

	private void writeSkin (Skin obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<Skin-" + obj.getName() + ">" : "<Skin-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Skin");

		json.writeName("attachments");
		Array<SkinEntry> sortedAttachments = new Array<>(obj.getAttachments());
		sortedAttachments.sort( (a, b) -> {
			int slotCompare = Integer.compare(a.getSlotIndex(), b.getSlotIndex());
			return slotCompare != 0 ? slotCompare : a.getPlaceholder().compareTo(b.getPlaceholder());
		});
		json.writeArrayStart();
		for (SkinEntry item : sortedAttachments) {
			if (item == null)
				json.writeNull();
			else
				writeSkinEntry(item);
		}
		json.writeArrayEnd();

		json.writeName("bones");
		json.writeArrayStart();
		for (BoneData item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBoneData(item);
		}
		json.writeArrayEnd();

		json.writeName("constraints");
		json.writeArrayStart();
		for (ConstraintData item : obj.getConstraints()) {
			if (item == null)
				json.writeNull();
			else
				writeConstraintData(item);
		}
		json.writeArrayEnd();

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeObjectEnd();
	}

	private void writeSkinEntry (Skin.SkinEntry obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SkinEntry-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SkinEntry");

		json.writeName("slotIndex");
		json.writeValue(obj.getSlotIndex());

		json.writeName("placeholder");
		json.writeValue(obj.getPlaceholder());

		json.writeName("attachment");
		writeAttachment(obj.getAttachment());

		json.writeObjectEnd();
	}

	private void writeSlider (Slider obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Slider-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Slider");

		json.writeName("bone");
		if (obj.getBone() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getBone());
		}

		json.writeName("slot");
		if (obj.getSlot() == null) {
			json.writeNull();
		} else {
			writeSlot(obj.getSlot());
		}

		json.writeName("relative");
		if (obj.getRelative() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getRelative());
		}

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writeSliderData(obj.getData());

		json.writeName("pose");
		writeSliderPose(obj.getPose());

		json.writeName("appliedPose");
		writeSliderPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeSliderData (SliderData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<SliderData-" + obj.getName() + ">" : "<SliderData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SliderData");

		json.writeName("animation");
		writeAnimation(obj.getAnimation());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("loop");
		json.writeValue(obj.getLoop());

		json.writeName("bone");
		if (obj.getBone() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getBone());
		}

		json.writeName("vertexSource");
		if (obj.getVertexSource() == null) {
			json.writeNull();
		} else {
			writeVertexSource(obj.getVertexSource());
		}

		json.writeName("relative");
		if (obj.getRelative() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getRelative());
		}

		json.writeName("property");
		if (obj.getProperty() == null) {
			json.writeNull();
		} else {
			writeFromProperty(obj.getProperty());
		}

		json.writeName("offset");
		json.writeValue(obj.getOffset());

		json.writeName("scale");
		json.writeValue(obj.getScale());

		json.writeName("max");
		json.writeValue(obj.getMax());

		json.writeName("softness");
		json.writeValue(obj.getSoftness());

		json.writeName("local");
		json.writeValue(obj.getLocal());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writeSliderPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeSliderPose (SliderPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SliderPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SliderPose");

		json.writeName("time");
		json.writeValue(obj.getTime());

		json.writeName("mix");
		json.writeValue(obj.getMix());

		json.writeObjectEnd();
	}

	private void writeSlot (Slot obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Slot-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Slot");

		json.writeName("bone");
		writeBone(obj.getBone());

		json.writeName("hidden");
		json.writeValue(obj.isHidden());

		json.writeName("data");
		writeSlotData(obj.getData());

		json.writeName("pose");
		writeSlotPose(obj.getPose());

		json.writeName("appliedPose");
		writeSlotPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeSlotData (SlotData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<SlotData-" + obj.getName() + ">" : "<SlotData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotData");

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("index");
		json.writeValue(obj.getIndex());

		json.writeName("boneData");
		writeBoneData(obj.getBoneData());

		json.writeName("groups");
		json.writeArrayStart();
		for (GroupData item : obj.getGroups()) {
			if (item == null)
				json.writeNull();
			else
				writeGroupData(item);
		}
		json.writeArrayEnd();

		json.writeName("attachmentName");
		json.writeValue(obj.getAttachmentName());

		json.writeName("visible");
		json.writeValue(obj.getVisible());

		json.writeName("setupPose");
		writeSlotPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeSlotPose (SlotPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<SlotPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("SlotPose");

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("darkColor");
		if (obj.getDarkColor() == null) {
			json.writeNull();
		} else {
			writeColor(obj.getDarkColor());
		}

		json.writeName("attachment");
		if (obj.getAttachment() == null) {
			json.writeNull();
		} else {
			writeAttachment(obj.getAttachment());
		}

		json.writeName("sequenceIndex");
		json.writeValue(obj.getSequenceIndex());

		json.writeName("deform");
		writeFloatArray(obj.getDeform());

		json.writeName("block");
		if (obj.getBlock() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (float item : obj.getBlock()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("blendMode");
		json.writeValue(obj.getBlendMode().name());

		json.writeName("blendFallback");
		json.writeValue(obj.getBlendFallback().name());

		json.writeName("blendSpill");
		json.writeValue(obj.getBlendSpill());

		json.writeName("blendAmount");
		json.writeValue(obj.getBlendAmount());

		json.writeObjectEnd();
	}

	private void writeStroke (Stroke obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<Stroke-" + obj.getName() + ">" : "<Stroke-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Stroke");

		json.writeName("width");
		json.writeValue(obj.getWidth());

		json.writeName("join");
		json.writeValue(obj.getJoin().name());

		json.writeName("cap");
		json.writeValue(obj.getCap().name());

		json.writeName("align");
		json.writeValue(obj.getAlign().name());

		json.writeName("miterLimit");
		json.writeValue(obj.getMiterLimit());

		json.writeName("dash");
		if (obj.getDash() == null) {
			json.writeNull();
		} else {
			writeDash(obj.getDash());
		}

		json.writeName("taper");
		if (obj.getTaper() == null) {
			json.writeNull();
		} else {
			writeTaper(obj.getTaper());
		}

		json.writeName("blockDash");
		json.writeValue(obj.getBlockDash());

		json.writeName("blockTaper");
		json.writeValue(obj.getBlockTaper());

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("visible");
		json.writeValue(obj.getVisible());

		json.writeName("color");
		writeColor(obj.getColor());

		json.writeName("blend");
		if (obj.getBlend() == null) {
			json.writeNull();
		} else {
			json.writeValue(obj.getBlend().name());
		}

		json.writeName("gradient");
		if (obj.getGradient() == null) {
			json.writeNull();
		} else {
			writePaint(obj.getGradient());
		}

		json.writeName("texture");
		if (obj.getTexture() == null) {
			json.writeNull();
		} else {
			writePaint(obj.getTexture());
		}

		json.writeName("trim");
		if (obj.getTrim() == null) {
			json.writeNull();
		} else {
			writeTrim(obj.getTrim());
		}

		json.writeName("feather");
		if (obj.getFeather() == null) {
			json.writeNull();
		} else {
			writeFeather(obj.getFeather());
		}

		json.writeName("local");
		json.writeValue(obj.getLocal());

		json.writeName("contours");
		if (obj.getContours() == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int item : obj.getContours()) {
				json.writeValue(item);
			}
			json.writeArrayEnd();
		}

		json.writeName("rotated");
		json.writeValue(obj.getRotated());

		json.writeName("bone");
		json.writeValue(obj.getBone());

		json.writeName("blockIndex");
		json.writeValue(obj.getBlockIndex());

		json.writeName("blockTrim");
		json.writeValue(obj.getBlockTrim());

		json.writeName("blockFeather");
		json.writeValue(obj.getBlockFeather());

		json.writeName("blockGradient");
		json.writeValue(obj.getBlockGradient());

		json.writeName("blockTexture");
		json.writeValue(obj.getBlockTexture());

		json.writeObjectEnd();
	}

	private void writeDash (Stroke.Dash obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Dash-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Dash");

		json.writeName("pattern");
		json.writeArrayStart();
		for (float item : obj.getPattern()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("phase");
		json.writeValue(obj.getPhase());

		json.writeName("fit");
		json.writeValue(obj.getFit());

		json.writeObjectEnd();
	}

	private void writeTaper (Stroke.Taper obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Taper-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Taper");

		json.writeName("startLength");
		json.writeValue(obj.getStartLength());

		json.writeName("endLength");
		json.writeValue(obj.getEndLength());

		json.writeName("startWidth");
		json.writeValue(obj.getStartWidth());

		json.writeName("endWidth");
		json.writeValue(obj.getEndWidth());

		json.writeName("startEase");
		json.writeValue(obj.getStartEase());

		json.writeName("endEase");
		json.writeValue(obj.getEndEase());

		json.writeName("relative");
		json.writeValue(obj.getRelative());

		json.writeObjectEnd();
	}

	private void writeStyle (Style obj) {
		if (obj instanceof Fill) {
			writeFill((Fill)obj);
		} else if (obj instanceof Stroke) {
			writeStroke((Stroke)obj);
		} else {
			throw new RuntimeException("Unknown Style type: " + obj.getClass().getName());
		}
	}

	private void writeTransformConstraint (TransformConstraint obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TransformConstraint-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TransformConstraint");

		json.writeName("bones");
		json.writeArrayStart();
		for (Bone item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBone(item);
		}
		json.writeArrayEnd();

		json.writeName("source");
		if (obj.getSource() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getSource());
		}

		json.writeName("sourceSlot");
		if (obj.getSourceSlot() == null) {
			json.writeNull();
		} else {
			writeSlot(obj.getSourceSlot());
		}

		json.writeName("relativeSource");
		if (obj.getRelativeSource() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getRelativeSource());
		}

		json.writeName("relativeTarget");
		if (obj.getRelativeTarget() == null) {
			json.writeNull();
		} else {
			writeBone(obj.getRelativeTarget());
		}

		json.writeName("active");
		json.writeValue(obj.isActive());

		json.writeName("data");
		writeTransformConstraintData(obj.getData());

		json.writeName("pose");
		writeTransformConstraintPose(obj.getPose());

		json.writeName("appliedPose");
		writeTransformConstraintPose(obj.getAppliedPose());

		json.writeObjectEnd();
	}

	private void writeTransformConstraintData (TransformConstraintData obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = obj.getName() != null ? "<TransformConstraintData-" + obj.getName() + ">"
			: "<TransformConstraintData-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TransformConstraintData");

		json.writeName("bones");
		json.writeArrayStart();
		for (BoneData item : obj.getBones()) {
			if (item == null)
				json.writeNull();
			else
				writeBoneData(item);
		}
		json.writeArrayEnd();

		json.writeName("source");
		if (obj.getSource() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getSource());
		}

		json.writeName("vertexSource");
		if (obj.getVertexSource() == null) {
			json.writeNull();
		} else {
			writeVertexSource(obj.getVertexSource());
		}

		json.writeName("relativeSource");
		if (obj.getRelativeSource() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getRelativeSource());
		}

		json.writeName("relativeTarget");
		if (obj.getRelativeTarget() == null) {
			json.writeNull();
		} else {
			writeBoneData(obj.getRelativeTarget());
		}

		json.writeName("offsetRotation");
		json.writeValue(obj.getOffsetRotation());

		json.writeName("offsetX");
		json.writeValue(obj.getOffsetX());

		json.writeName("offsetY");
		json.writeValue(obj.getOffsetY());

		json.writeName("offsetScaleX");
		json.writeValue(obj.getOffsetScaleX());

		json.writeName("offsetScaleY");
		json.writeValue(obj.getOffsetScaleY());

		json.writeName("offsetShearY");
		json.writeValue(obj.getOffsetShearY());

		json.writeName("localSource");
		json.writeValue(obj.getLocalSource());

		json.writeName("localTarget");
		json.writeValue(obj.getLocalTarget());

		json.writeName("additive");
		json.writeValue(obj.getAdditive());

		json.writeName("clamp");
		json.writeValue(obj.getClamp());

		json.writeName("softness");
		json.writeValue(obj.getSoftness());

		json.writeName("properties");
		json.writeArrayStart();
		for (FromProperty item : obj.getProperties()) {
			if (item == null)
				json.writeNull();
			else
				writeFromProperty(item);
		}
		json.writeArrayEnd();

		json.writeName("name");
		json.writeValue(obj.getName());

		json.writeName("setupPose");
		writeTransformConstraintPose(obj.getSetupPose());

		json.writeName("skinRequired");
		json.writeValue(obj.getSkinRequired());

		json.writeObjectEnd();
	}

	private void writeFromDirection (TransformConstraintData.FromDirection obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromDirection-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromDirection");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromDistance (TransformConstraintData.FromDistance obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromDistance-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromDistance");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromProperty (TransformConstraintData.FromProperty obj) {
		if (obj instanceof TransformConstraintData.FromDirection) {
			writeFromDirection((TransformConstraintData.FromDirection)obj);
		} else if (obj instanceof TransformConstraintData.FromDistance) {
			writeFromDistance((TransformConstraintData.FromDistance)obj);
		} else if (obj instanceof TransformConstraintData.FromRotate) {
			writeFromRotate((TransformConstraintData.FromRotate)obj);
		} else if (obj instanceof TransformConstraintData.FromScaleX) {
			writeFromScaleX((TransformConstraintData.FromScaleX)obj);
		} else if (obj instanceof TransformConstraintData.FromScaleY) {
			writeFromScaleY((TransformConstraintData.FromScaleY)obj);
		} else if (obj instanceof TransformConstraintData.FromShearY) {
			writeFromShearY((TransformConstraintData.FromShearY)obj);
		} else if (obj instanceof TransformConstraintData.FromX) {
			writeFromX((TransformConstraintData.FromX)obj);
		} else if (obj instanceof TransformConstraintData.FromY) {
			writeFromY((TransformConstraintData.FromY)obj);
		} else {
			throw new RuntimeException("Unknown FromProperty type: " + obj.getClass().getName());
		}
	}

	private void writeFromRotate (TransformConstraintData.FromRotate obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromRotate-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromRotate");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromScaleX (TransformConstraintData.FromScaleX obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromScaleX-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromScaleX");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromScaleY (TransformConstraintData.FromScaleY obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromScaleY-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromScaleY");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromShearY (TransformConstraintData.FromShearY obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromShearY-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromShearY");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromX (TransformConstraintData.FromX obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromX-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromX");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeFromY (TransformConstraintData.FromY obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<FromY-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("FromY");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("to");
		json.writeArrayStart();
		for (ToProperty item : obj.to) {
			if (item == null)
				json.writeNull();
			else
				writeToProperty(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeToDirection (TransformConstraintData.ToDirection obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToDirection-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToDirection");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToDistance (TransformConstraintData.ToDistance obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToDistance-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToDistance");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToProperty (TransformConstraintData.ToProperty obj) {
		if (obj instanceof TransformConstraintData.ToDirection) {
			writeToDirection((TransformConstraintData.ToDirection)obj);
		} else if (obj instanceof TransformConstraintData.ToDistance) {
			writeToDistance((TransformConstraintData.ToDistance)obj);
		} else if (obj instanceof TransformConstraintData.ToRotate) {
			writeToRotate((TransformConstraintData.ToRotate)obj);
		} else if (obj instanceof TransformConstraintData.ToScaleX) {
			writeToScaleX((TransformConstraintData.ToScaleX)obj);
		} else if (obj instanceof TransformConstraintData.ToScaleY) {
			writeToScaleY((TransformConstraintData.ToScaleY)obj);
		} else if (obj instanceof TransformConstraintData.ToShearY) {
			writeToShearY((TransformConstraintData.ToShearY)obj);
		} else if (obj instanceof TransformConstraintData.ToX) {
			writeToX((TransformConstraintData.ToX)obj);
		} else if (obj instanceof TransformConstraintData.ToY) {
			writeToY((TransformConstraintData.ToY)obj);
		} else {
			throw new RuntimeException("Unknown ToProperty type: " + obj.getClass().getName());
		}
	}

	private void writeToRotate (TransformConstraintData.ToRotate obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToRotate-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToRotate");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToScaleX (TransformConstraintData.ToScaleX obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToScaleX-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToScaleX");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToScaleY (TransformConstraintData.ToScaleY obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToScaleY-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToScaleY");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToShearY (TransformConstraintData.ToShearY obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToShearY-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToShearY");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToX (TransformConstraintData.ToX obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToX-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToX");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeToY (TransformConstraintData.ToY obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<ToY-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("ToY");

		json.writeName("offset");
		json.writeValue(obj.offset);

		json.writeName("max");
		json.writeValue(obj.max);

		json.writeName("scale");
		json.writeValue(obj.scale);

		json.writeObjectEnd();
	}

	private void writeTransformConstraintPose (TransformConstraintPose obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<TransformConstraintPose-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("TransformConstraintPose");

		json.writeName("mixRotate");
		json.writeValue(obj.getMixRotate());

		json.writeName("mixX");
		json.writeValue(obj.getMixX());

		json.writeName("mixY");
		json.writeValue(obj.getMixY());

		json.writeName("mixScaleX");
		json.writeValue(obj.getMixScaleX());

		json.writeName("mixScaleY");
		json.writeValue(obj.getMixScaleY());

		json.writeName("mixShearY");
		json.writeValue(obj.getMixShearY());

		json.writeName("mixDistance");
		json.writeValue(obj.getMixDistance());

		json.writeName("mixDirection");
		json.writeValue(obj.getMixDirection());

		json.writeObjectEnd();
	}

	private void writeTrim (Trim obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<Trim-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("Trim");

		json.writeName("start");
		json.writeValue(obj.getStart());

		json.writeName("end");
		json.writeValue(obj.getEnd());

		json.writeName("offset");
		json.writeValue(obj.getOffset());

		json.writeName("sequential");
		json.writeValue(obj.getSequential());

		json.writeObjectEnd();
	}

	private void writeVertexAttachment (VertexAttachment obj) {
		if (obj instanceof BoundingBoxAttachment) {
			writeBoundingBoxAttachment((BoundingBoxAttachment)obj);
		} else if (obj instanceof ClippingAttachment) {
			writeClippingAttachment((ClippingAttachment)obj);
		} else if (obj instanceof MeshAttachment) {
			writeMeshAttachment((MeshAttachment)obj);
		} else if (obj instanceof PathAttachment) {
			writePathAttachment((PathAttachment)obj);
		} else if (obj instanceof ShapeAttachment) {
			writeShapeAttachment((ShapeAttachment)obj);
		} else {
			throw new RuntimeException("Unknown VertexAttachment type: " + obj.getClass().getName());
		}
	}

	private void writeVertexSource (VertexSource obj) {
		if (visitedObjects.containsKey(obj)) {
			json.writeValue(visitedObjects.get(obj));
			return;
		}
		String refString = "<VertexSource-" + (nextId++) + ">";
		visitedObjects.put(obj, refString);

		json.writeObjectStart();
		json.writeName("refString");
		json.writeValue(refString);
		json.writeName("type");
		json.writeValue("VertexSource");

		json.writeName("slot");
		writeSlotData(obj.getSlot());

		json.writeName("attachment");
		writeVertexAttachment(obj.getAttachment());

		json.writeName("vertices");
		json.writeArrayStart();
		for (int item : obj.getVertices()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeName("weight1");
		json.writeValue(obj.getWeight1());

		json.writeName("weight2");
		json.writeValue(obj.getWeight2());

		json.writeName("reference");
		json.writeArrayStart();
		for (float item : obj.getReference()) {
			json.writeValue(item);
		}
		json.writeArrayEnd();

		json.writeObjectEnd();
	}

	private void writeColor (Color obj) {
		if (obj == null) {
			json.writeNull();
		} else {
			json.writeObjectStart();
			json.writeName("r");
			json.writeValue(obj.r);
			json.writeName("g");
			json.writeValue(obj.g);
			json.writeName("b");
			json.writeValue(obj.b);
			json.writeName("a");
			json.writeValue(obj.a);
			json.writeObjectEnd();
		}
	}

	private void writeTextureRegion (TextureRegion obj) {
		if (obj == null) {
			json.writeNull();
		} else {
			json.writeObjectStart();
			json.writeName("u");
			json.writeValue(obj.getU());
			json.writeName("v");
			json.writeValue(obj.getV());
			json.writeName("u2");
			json.writeValue(obj.getU2());
			json.writeName("v2");
			json.writeValue(obj.getV2());
			json.writeName("width");
			json.writeValue(obj.getRegionWidth());
			json.writeName("height");
			json.writeValue(obj.getRegionHeight());
			json.writeObjectEnd();
		}
	}

	private void writeIntArray (IntArray obj) {
		if (obj == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int i = 0; i < obj.size; i++) {
				json.writeValue(obj.get(i));
			}
			json.writeArrayEnd();
		}
	}

	private void writeFloatArray (FloatArray obj) {
		if (obj == null) {
			json.writeNull();
		} else {
			json.writeArrayStart();
			for (int i = 0; i < obj.size; i++) {
				json.writeValue(obj.get(i));
			}
			json.writeArrayEnd();
		}
	}
}
