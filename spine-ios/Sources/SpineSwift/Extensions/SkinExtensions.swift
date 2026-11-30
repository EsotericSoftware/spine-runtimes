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

// MARK: - Skin Extensions

extension Skin {
    /// Get all entries (slot/attachment pairs) in this skin
    public func getEntries() -> [SkinEntry] {
        guard let entriesPtr = spine_skin_get_entries(_ptr.assumingMemoryBound(to: spine_skin_wrapper.self)) else {
            return []
        }

        defer {
            spine_skin_entries_dispose(entriesPtr)
        }

        let numEntries = Int(spine_skin_entries_get_num_entries(entriesPtr))
        var entries: [SkinEntry] = []

        for i in 0..<numEntries {
            guard let entryPtr = spine_skin_entries_get_entry(entriesPtr, Int32(i)) else {
                continue
            }

            let slotIndex = Int(spine_skin_entry_get_slot_index(entryPtr))

            guard let namePtr = spine_skin_entry_get_name(entryPtr) else {
                continue
            }
            let name = String(cString: namePtr)

            let attachmentPtr = spine_skin_entry_get_attachment(entryPtr)
            var attachment: Attachment? = nil

            if let attachmentPtr = attachmentPtr {
                // Use RTTI to determine the concrete attachment type
                let rtti = spine_attachment_get_rtti(attachmentPtr)
                guard let classNamePtr = spine_rtti_get_class_name(rtti) else {
                    continue
                }
                let className = String(cString: classNamePtr)

                switch className {
                case "RegionAttachment":
                    attachment = RegionAttachment(
                        fromPointer: UnsafeMutableRawPointer(attachmentPtr).assumingMemoryBound(to: spine_region_attachment_wrapper.self))
                case "MeshAttachment":
                    attachment = MeshAttachment(
                        fromPointer: UnsafeMutableRawPointer(attachmentPtr).assumingMemoryBound(to: spine_mesh_attachment_wrapper.self))
                case "BoundingBoxAttachment":
                    attachment = BoundingBoxAttachment(
                        fromPointer: UnsafeMutableRawPointer(attachmentPtr).assumingMemoryBound(to: spine_bounding_box_attachment_wrapper.self))
                case "ClippingAttachment":
                    attachment = ClippingAttachment(
                        fromPointer: UnsafeMutableRawPointer(attachmentPtr).assumingMemoryBound(to: spine_clipping_attachment_wrapper.self))
                case "PathAttachment":
                    attachment = PathAttachment(
                        fromPointer: UnsafeMutableRawPointer(attachmentPtr).assumingMemoryBound(to: spine_path_attachment_wrapper.self))
                case "PointAttachment":
                    attachment = PointAttachment(
                        fromPointer: UnsafeMutableRawPointer(attachmentPtr).assumingMemoryBound(to: spine_point_attachment_wrapper.self))
                default:
                    // Unknown attachment type, treat as generic Attachment
                    attachment = nil
                }
            }

            entries.append(
                SkinEntry(
                    slotIndex: slotIndex,
                    name: name,
                    attachment: attachment
                ))
        }

        return entries
    }
}
