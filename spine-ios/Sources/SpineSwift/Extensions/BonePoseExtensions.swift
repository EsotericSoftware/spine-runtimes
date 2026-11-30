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

import Foundation
import SpineC

// MARK: - BonePose Extensions

extension BonePose {
    /// Transform world coordinates to local coordinates
    public func worldToLocal(worldX: Float, worldY: Float) -> Vector {
        let output = ArrayFloat()
        spine_bone_pose_world_to_local_v(
            _ptr.assumingMemoryBound(to: spine_bone_pose_wrapper.self),
            worldX, worldY,
            output._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        let vector = Vector(x: output[0], y: output[1])
        return vector
    }

    /// Transform local coordinates to world coordinates
    public func localToWorld(localX: Float, localY: Float) -> Vector {
        let output = ArrayFloat()
        spine_bone_pose_local_to_world_v(
            _ptr.assumingMemoryBound(to: spine_bone_pose_wrapper.self),
            localX, localY,
            output._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        let vector = Vector(x: output[0], y: output[1])
        return vector
    }

    /// Transform world coordinates to parent coordinates
    public func worldToParent(worldX: Float, worldY: Float) -> Vector {
        let output = ArrayFloat()
        spine_bone_pose_world_to_parent_v(
            _ptr.assumingMemoryBound(to: spine_bone_pose_wrapper.self),
            worldX, worldY,
            output._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        let vector = Vector(x: output[0], y: output[1])
        return vector
    }

    /// Transform parent coordinates to world coordinates
    public func parentToWorld(parentX: Float, parentY: Float) -> Vector {
        let output = ArrayFloat()
        spine_bone_pose_parent_to_world_v(
            _ptr.assumingMemoryBound(to: spine_bone_pose_wrapper.self),
            parentX, parentY,
            output._ptr.assumingMemoryBound(to: spine_array_float_wrapper.self))
        let vector = Vector(x: output[0], y: output[1])
        return vector
    }
}
