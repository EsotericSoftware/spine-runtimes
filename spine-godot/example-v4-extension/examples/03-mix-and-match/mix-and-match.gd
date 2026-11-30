#
# Spine Runtimes License Agreement
# Last updated November 14, 2026. Replaces all prior versions.
#
# Copyright (c) 2013-2026, Esoteric Software LLC
#
# You may integrate the Spine Runtimes into software or otherwise create
# derivative works of the Spine Runtimes (collectively, "Products"), provided
# that:
#   (a) each user of the Products obtains their own Spine Editor license, unless
#   you have licensed the Spine Editor and comply with Section 2 of the Spine
#   Editor License Agreement (https://esotericsoftware.com/spine-editor-license);
#   (b) Products made available to others do not substitute for the Spine Editor
#   in creating or editing skeletons or animations for the Spine Runtimes; and
#   (c) redistribution of the Products in any form includes this license and
#   copyright notice.
# A user is any person or entity that uses a Product other than to integrate
# or evaluate the Spine Runtimes.
#
# THE SPINE RUNTIMES ARE PROVIDED BY ESOTERIC SOFTWARE LLC "AS IS" AND ANY
# EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
# WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
# DISCLAIMED. IN NO EVENT SHALL ESOTERIC SOFTWARE LLC BE LIABLE FOR ANY
# DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
# (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES,
# BUSINESS INTERRUPTION, OR LOSS OF USE, DATA, OR PROFITS) HOWEVER CAUSED AND
# ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THE
# SPINE RUNTIMES, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#

extends SpineSprite

func _ready():
	var data = get_skeleton().get_data()
	var custom_skin = new_skin("custom-skin")
	var skin_base = data.find_skin("skin-base")
	custom_skin.add_skin(skin_base)
	custom_skin.add_skin(data.find_skin("nose/short"))
	custom_skin.add_skin(data.find_skin("eyelids/girly"))
	custom_skin.add_skin(data.find_skin("eyes/violet"))
	custom_skin.add_skin(data.find_skin("hair/brown"))
	custom_skin.add_skin(data.find_skin("clothes/hoodie-orange"))
	custom_skin.add_skin(data.find_skin("legs/pants-jeans"))
	custom_skin.add_skin(data.find_skin("accessories/bag"))
	custom_skin.add_skin(data.find_skin("accessories/hat-red-yellow"))
	get_skeleton().set_skin(custom_skin);

	for el in custom_skin.get_attachments():
		var entry: SpineSkinEntry = el
		print(str(entry.get_slot_index()) + " " + entry.get_name())

	get_animation_state().set_animation("dance", true, 0)
