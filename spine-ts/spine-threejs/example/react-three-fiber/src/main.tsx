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

import * as spine from "@esotericsoftware/spine-threejs";
import { Canvas, useFrame } from "@react-three/fiber";
import React, { useEffect, useMemo, useState } from "react";
import { createRoot } from "react-dom/client";
import * as THREE from "three";

type SpineAsset = {
  skeletonData: spine.SkeletonData;
};

const baseUrl = "/";
const skeletonFile = "raptor-pro.json";
const atlasFile = "raptor-pma.atlas";
const animationName = "walk";

function useSpineAsset(): SpineAsset | null {
  const [asset, setAsset] = useState<SpineAsset | null>(null);

  useEffect(() => {
    let cancelled = false;
    const assetManager = new spine.AssetManager(baseUrl);
    assetManager.loadText(skeletonFile);
    assetManager.loadTextureAtlas(atlasFile);

    assetManager.loadAll().then(() => {
      if (cancelled) return;

      const atlas = assetManager.require(atlasFile) as spine.TextureAtlas;
      const atlasLoader = new spine.AtlasAttachmentLoader(atlas);
      const skeletonJson = new spine.SkeletonJson(atlasLoader);
      skeletonJson.scale = 0.4;

      setAsset({
        skeletonData: skeletonJson.readSkeletonData(assetManager.require(skeletonFile)),
      });
    });

    return () => {
      cancelled = true;
    };
  }, []);

  return asset;
}

function SpineRaptor() {
  const asset = useSpineAsset();
  const skeletonMesh = useMemo(() => {
    if (!asset) return null;

    const mesh = new spine.SkeletonMesh({
      skeletonData: asset.skeletonData,
      materialFactory(parameters) {
        return new THREE.MeshBasicMaterial(parameters);
      },
    });

    mesh.state.setAnimation(0, animationName, true);
    mesh.position.set(-50, -150, 0);
    return mesh;
  }, [asset]);

  useEffect(() => {
    return () => {
      skeletonMesh?.dispose();
    };
  }, [skeletonMesh]);

  useFrame((_, delta) => {
    skeletonMesh?.update(delta);
  });

  return skeletonMesh ? <primitive object={skeletonMesh} /> : null;
}

function Scene() {
  return (
    <>
      <color attach="background" args={["#20232a"]} />
      <SpineRaptor />
      <gridHelper args={[600, 12, "#555", "#333"]} position={[0, 0, 0]} rotation={[Math.PI / 2, 0, 0]} />
    </>
  );
}

createRoot(document.getElementById("root")!).render(
  <React.StrictMode>
    <Canvas flat camera={{ position: [0, 50, 450], fov: 75, near: 1, far: 3000 }}>
      <Scene />
    </Canvas>
  </React.StrictMode>,
);
