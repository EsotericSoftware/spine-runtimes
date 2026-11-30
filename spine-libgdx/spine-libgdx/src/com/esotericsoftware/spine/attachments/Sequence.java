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

package com.esotericsoftware.spine.attachments;

import java.util.Arrays;

import com.badlogic.gdx.graphics.g2d.TextureRegion;

import com.esotericsoftware.spine.SlotPose;

/** Holds texture regions, UVs, and vertex offsets for rendering a region or mesh attachment. {@link #regions Regions} must be
 * populated and {@link #update(HasSequence)} called before use. */
public class Sequence {
	static private int nextID;

	private final int id = nextID();
	private final TextureRegion[] regions;
	private final boolean pathSuffix;
	private float[][] uvs, offsets;
	private int start, digits, setupIndex;

	/** @param count The number of texture regions this sequence will display.
	 * @param pathSuffix If true, the {@link #getPath(String, int) path} has a numeric suffix. If false, all regions will use the
	 *           same path, so <code>count</code> should be 1. */
	public Sequence (int count, boolean pathSuffix) {
		regions = new TextureRegion[count];
		this.pathSuffix = pathSuffix;
	}

	/** Copy constructor. */
	public Sequence (Sequence other) {
		int regionCount = other.regions.length;
		regions = Arrays.copyOf(other.regions, other.regions.length);

		start = other.start;
		digits = other.digits;
		setupIndex = other.setupIndex;
		pathSuffix = other.pathSuffix;

		if (other.uvs != null) {
			uvs = new float[regionCount][];
			for (int i = 0; i < regionCount; i++)
				uvs[i] = Arrays.copyOf(other.uvs[i], other.uvs[i].length);
		}
		if (other.offsets != null) {
			offsets = new float[regionCount][];
			for (int i = 0; i < regionCount; i++)
				offsets[i] = Arrays.copyOf(other.offsets[i], other.offsets[i].length);
		}
	}

	/** Computes UVs and offsets for the specified attachment. Must be called if the regions or attachment properties are
	 * changed. */
	public void update (HasSequence attachment) {
		int regionCount = regions.length;
		if (attachment instanceof RegionAttachment region) {
			uvs = new float[regionCount][8];
			offsets = new float[regionCount][8];
			for (int i = 0; i < regionCount; i++) {
				RegionAttachment.computeUVs(regions[i], region.x, region.y, region.scaleX, region.scaleY, region.rotation,
					region.width, region.height, offsets[i], uvs[i]);
			}
		} else if (attachment instanceof MeshAttachment mesh) {
			float[] regionUVs = mesh.regionUVs;
			uvs = new float[regionCount][regionUVs.length];
			offsets = null;
			for (int i = 0; i < regionCount; i++)
				MeshAttachment.computeUVs(regions[i], regionUVs, uvs[i]);
		}
	}

	/** The list of texture regions this sequence will display. */
	public TextureRegion[] getRegions () {
		return regions;
	}

	/** Returns the {@link #regions} index for the {@link SlotPose#getSequenceIndex()}. */
	public int resolveIndex (SlotPose pose) {
		int index = pose.getSequenceIndex();
		if (index == -1) index = setupIndex;
		if (index >= regions.length) index = regions.length - 1;
		return index;
	}

	/** Returns the {@link #regions} index to display for the specified time and mode.
	 * @param index The sequence index of the frame before <code>time</code>.
	 * @param beforeTime The time of the frame before <code>time</code>.
	 * @param delay Seconds between sequence frames. */
	public int indexAt (float time, SequenceMode mode, int index, float beforeTime, float delay) {
		if (mode == SequenceMode.hold) return index;
		int count = regions.length;
		index += (time - beforeTime) / delay + 0.0001f;
		switch (mode) {
		case once -> index = Math.min(count - 1, index);
		case loop -> index %= count;
		case pingpong -> {
			int n = (count << 1) - 2;
			index = n == 0 ? 0 : index % n;
			if (index >= count) index = n - index;
		}
		case onceReverse -> index = Math.max(count - 1 - index, 0);
		case loopReverse -> index = count - 1 - (index % count);
		case pingpongReverse -> {
			int n = (count << 1) - 2;
			index = n == 0 ? 0 : (index + count - 1) % n;
			if (index >= count) index = n - index;
		}
		}
		return index;
	}

	/** Returns the texture region from {@link #regions} for the specified index. */
	public TextureRegion getRegion (int index) {
		return regions[index];
	}

	/** Returns the UVs for the specified index. {@link #regions Regions} must be populated and {@link #update(HasSequence)} called
	 * before calling this method. */
	public float[] getUVs (int index) {
		return uvs[index];
	}

	/** Returns vertex offsets from the center of a {@link RegionAttachment}. Invalid to call for a {@link MeshAttachment}. */
	public float[] getOffsets (int index) {
		return offsets[index];
	}

	/** The starting number for the numeric {@link #getPath(String, int) path} suffix. */
	public int getStart () {
		return start;
	}

	public void setStart (int start) {
		this.start = start;
	}

	/** The minimum number of digits in the numeric {@link #getPath(String, int) path} suffix, for zero padding. 0 for no zero
	 * padding. */
	public int getDigits () {
		return digits;
	}

	public void setDigits (int digits) {
		this.digits = digits;
	}

	/** The {@link Sequence#regions} index of the region to show for the setup pose. */
	public int getSetupIndex () {
		return setupIndex;
	}

	public void setSetupIndex (int index) {
		this.setupIndex = index;
	}

	/** Returns true if the {@link #getPath(String, int) path} has a numeric suffix. */
	public boolean hasPathSuffix () {
		return pathSuffix;
	}

	/** Returns the specified base path with an optional numeric suffix for the specified index. */
	public String getPath (String basePath, int index) {
		if (!pathSuffix) return basePath;
		var buffer = new StringBuilder(basePath.length() + digits);
		buffer.append(basePath);
		String frame = Integer.toString(start + index);
		for (int i = digits - frame.length(); i > 0; i--)
			buffer.append('0');
		buffer.append(frame);
		return buffer.toString();
	}

	/** Returns a unique ID for this attachment. */
	public int getId () {
		return id;
	}

	static private synchronized int nextID () {
		return nextID++;
	}

	/** Controls how {@link Sequence#regions} are displayed over time. */
	static public enum SequenceMode {
		hold, once, loop, pingpong, onceReverse, loopReverse, pingpongReverse;

		static public final SequenceMode[] values = values();
	}
}
