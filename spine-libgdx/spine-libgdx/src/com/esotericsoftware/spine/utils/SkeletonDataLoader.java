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

import com.badlogic.gdx.assets.AssetDescriptor;
import com.badlogic.gdx.assets.AssetLoaderParameters;
import com.badlogic.gdx.assets.AssetManager;
import com.badlogic.gdx.assets.loaders.AsynchronousAssetLoader;
import com.badlogic.gdx.assets.loaders.FileHandleResolver;
import com.badlogic.gdx.files.FileHandle;
import com.badlogic.gdx.graphics.g2d.TextureAtlas;
import com.badlogic.gdx.utils.Array;
import com.badlogic.gdx.utils.Null;

import com.esotericsoftware.spine.SkeletonBinary;
import com.esotericsoftware.spine.SkeletonData;
import com.esotericsoftware.spine.SkeletonJson;
import com.esotericsoftware.spine.attachments.AttachmentLoader;
import com.esotericsoftware.spine.attachments.AttachmentLoaderAtlas;

/** An asset loader to create and load skeleton data. The data file is assumed to be binary if it ends with <code>.skel</code>,
 * otherwise JSON is assumed. The {@link SkeletonDataParameter} can provide a texture atlas name or an {@link AttachmentLoader}.
 * If neither is provided, a texture atlas name based on the skeleton file name with an <code>.atlas</code> extension is used.
 * When a texture atlas name is used, the texture atlas is loaded by the asset manager as a dependency.
 * <p>
 * Example:
 * 
 * <pre>
 * // Load skeleton.json and skeleton.atlas:
 * assetManager.load("skeleton.json", SkeletonData.class);
 * // Or specify the atlas/AttachmentLoader and scale:
 * assetManager.setLoader(SkeletonData.class, new SkeletonDataLoader(new InternalFileHandleResolver()));
 * SkeletonDataParameter parameter = new SkeletonDataParameter("skeleton2x.atlas", 2);
 * assetManager.load("skeleton.json", SkeletonData.class, parameter);
 * </pre>
 */
public class SkeletonDataLoader extends AsynchronousAssetLoader<SkeletonData, SkeletonDataLoader.SkeletonDataParameter> {
	private SkeletonData skeletonData;

	public SkeletonDataLoader (FileHandleResolver resolver) {
		super(resolver);
	}

	public void loadAsync (AssetManager manager, String fileName, FileHandle file, @Null SkeletonDataParameter parameter) {
		float scale = 1;
		AttachmentLoader attachmentLoader = null;
		if (parameter != null) {
			scale = parameter.scale;
			if (parameter.attachmentLoader != null)
				attachmentLoader = parameter.attachmentLoader;
			else if (parameter.atlasName != null)
				attachmentLoader = new AttachmentLoaderAtlas(manager.get(parameter.atlasName, TextureAtlas.class));
		}
		if (attachmentLoader == null)
			attachmentLoader = new AttachmentLoaderAtlas(manager.get(file.pathWithoutExtension() + ".atlas", TextureAtlas.class));

		if (file.extension().equalsIgnoreCase("skel")) {
			var skeletonBinary = new SkeletonBinary(attachmentLoader);
			skeletonBinary.setScale(scale);
			skeletonData = skeletonBinary.readSkeletonData(file);
		} else {
			var skeletonJson = new SkeletonJson(attachmentLoader);
			skeletonJson.setScale(scale);
			skeletonData = skeletonJson.readSkeletonData(file);
		}
	}

	public SkeletonData loadSync (AssetManager manager, String fileName, FileHandle file, @Null SkeletonDataParameter parameter) {
		SkeletonData skeletonData = this.skeletonData;
		this.skeletonData = null;
		return skeletonData;
	}

	public Array<AssetDescriptor> getDependencies (String fileName, FileHandle file, @Null SkeletonDataParameter parameter) {
		if (parameter == null) return null;
		if (parameter.attachmentLoader != null) return null;
		var dependencies = new Array<AssetDescriptor>(true, 1, AssetDescriptor[]::new);
		dependencies.add(new AssetDescriptor(parameter.atlasName, TextureAtlas.class));
		return dependencies;
	}

	static public class SkeletonDataParameter extends AssetLoaderParameters<SkeletonData> {
		public String atlasName;
		public AttachmentLoader attachmentLoader;
		public float scale = 1;

		public SkeletonDataParameter () {
		}

		public SkeletonDataParameter (String atlasName) {
			this.atlasName = atlasName;
		}

		public SkeletonDataParameter (String atlasName, float scale) {
			this.atlasName = atlasName;
			this.scale = scale;
		}

		public SkeletonDataParameter (AttachmentLoader attachmentLoader) {
			this.attachmentLoader = attachmentLoader;
		}

		public SkeletonDataParameter (AttachmentLoader attachmentLoader, float scale) {
			this.attachmentLoader = attachmentLoader;
			this.scale = scale;
		}
	}
}
