//
// Spine Runtimes License Agreement
// Last updated November 14, 2026. Replaces all prior versions.
//
// Copyright (c) 2013-2026, Esoteric Software LLC
//
// You may integrate the Spine Runtimes into software or otherwise create
// derivative works of the Spine Runtimes (collectively, "Products"), provided
// that:
//   (a) each user of the Products obtains their own Spine Editor license, unless
//   you have licensed the Spine Editor and comply with Section 2 of the Spine
//   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
//   (b) Products made available to others do not substitute for the Spine Editor
//   in creating or editing skeletons or animations for the Spine Runtimes; and
//   (c) redistribution of the Products in any form includes this license and
//   copyright notice.
// A user is any person or entity that uses a Product other than to integrate
// or evaluate the Spine Runtimes.
//
// THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
// (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
// BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
// ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
// SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//

// AUTO GENERATED FILE, DO NOT EDIT.

import Foundation
import SpineC

/// Configures slot/attachment render effects.
@objc(SpineGroup)
@objcMembers
public class Group: NSObject, Posed {
    public let _ptr: UnsafeMutableRawPointer
    public let _groupPtr: spine_group
    public var _posedPtr: spine_posed { spine_group_cast_to_posed(_groupPtr)! }

    public init(fromPointer ptr: spine_group) {
        self._groupPtr = ptr
        self._ptr = UnsafeMutableRawPointer(ptr)
        super.init()
    }

    public convenience init(_ data: GroupData) {
        let ptr = spine_group_create(data._groupDataPtr)
        self.init(fromPointer: ptr!)
    }

    /// Copy constructor.
    public class func from(_ group: Group) -> Group {
        let ptr = spine_group_create2(group._groupPtr)
        return Group(fromPointer: ptr!)
    }

    public var rtti: Rtti {
        let result = spine_group_get_rtti(_groupPtr)
        return Rtti(fromPointer: result!)
    }

    /// The setup pose data. May be shared with multiple instances.
    public var data: GroupData {
        let result = spine_group_get_data(_groupPtr)
        return GroupData(fromPointer: result!)
    }

    /// The unconstrained pose for this object, set by animations and application code.
    public var pose: GroupPose {
        let result = spine_group_get_pose(_groupPtr)
        return GroupPose(fromPointer: result!)
    }

    /// The pose to use for rendering. If no constraints modified this pose during the last
    /// Skeleton::updateWorldTransform(Physics), this is the same as getPose(). Otherwise it is a
    /// copy of getPose() modified by constraints. Which pose is applied can change each time the
    /// world transform is updated, so the applied pose should not be kept across updates.
    public var appliedPose: GroupPose {
        let result = spine_group_get_applied_pose(_groupPtr)
        return GroupPose(fromPointer: result!)
    }

    /// Returns the constrained pose for a constraint to modify. The first time this is called after
    /// Skeleton::updateWorldTransform(Physics), the unconstrained pose is copied to the constrained
    /// pose, which becomes the applied pose.
    public func constrain(_ skeleton: Skeleton) -> GroupPose {
        let result = spine_group_constrain(_groupPtr, skeleton._skeletonPtr)
        return GroupPose(fromPointer: result!)
    }

    /// Copies the unconstrained pose to the constrained pose.
    public func resetConstrained(_ skeleton: Skeleton) {
        spine_group_reset_constrained(_groupPtr, skeleton._skeletonPtr)
    }

    /// Sets the applied pose to the unconstrained pose.
    public func unconstrained() {
        spine_group_unconstrained(_groupPtr)
    }

    /// Sets the unconstrained pose to the setup pose.
    public func setupPose() {
        spine_group_setup_pose(_groupPtr)
    }

    public class func rttiStatic() -> Rtti {
        let result = spine_group_rtti()
        return Rtti(fromPointer: result!)
    }

    public func dispose() {
        spine_group_dispose(_groupPtr)
    }
}