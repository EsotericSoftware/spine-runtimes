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

extends Node2D

@onready var player = $AnimationPlayer
@onready var spineboy = $Spineboy

var speed = 400;
var velocity_x = 0;

func _ready():
	player.play("cutscene")
	pass

func _process(delta):
	if (!player.is_playing()):
		if Input.is_action_just_released("ui_left"):
			spineboy.get_animation_state().set_animation("idle", true, 0)
			velocity_x = 0

		if Input.is_action_just_released("ui_right"):
			spineboy.get_animation_state().set_animation("idle", true, 0)
			velocity_x = 0

		if (Input.is_action_just_pressed("ui_right")):
			spineboy.get_animation_state().set_animation("run", true, 0)
			spineboy.get_skeleton().set_scale_x(1)
			velocity_x = 1

		if Input.is_action_just_pressed("ui_left"):
			spineboy.get_animation_state().set_animation("run", true, 0)
			spineboy.get_skeleton().set_scale_x(-1)
			velocity_x = -1

		spineboy.position.x += velocity_x * speed * delta
