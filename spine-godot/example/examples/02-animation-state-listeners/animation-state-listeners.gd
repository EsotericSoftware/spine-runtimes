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

onready var footstep_audio: AudioStreamPlayer = $FootstepAudio

func _animation_started(sprite: SpineSprite, animation_state: SpineAnimationState, track_entry: SpineTrackEntry):
	print("Animation started: " + track_entry.get_animation().get_name())

func _animation_interrupted(sprite: SpineSprite, animation_state: SpineAnimationState, track_entry: SpineTrackEntry):
	print("Animation interrupted: " + track_entry.get_animation().get_name())

func _animation_ended(sprite: SpineSprite, animation_state: SpineAnimationState, track_entry: SpineTrackEntry):
	print("Animation ended: " + track_entry.get_animation().get_name())

func _animation_completed(sprite: SpineSprite, animation_state: SpineAnimationState, track_entry: SpineTrackEntry):
	print("Animation completed: " + track_entry.get_animation().get_name())

func _animation_disposed(sprite: SpineSprite, animation_state: SpineAnimationState, track_entry: SpineTrackEntry):
	print("Animation disposed: " + track_entry.get_animation().get_name())
	
func _animation_event(sprite: SpineSprite, animation_state: SpineAnimationState, track_entry: SpineTrackEntry, event: SpineEvent):
	print("Animation event: " + track_entry.get_animation().get_name() + ", " + event.get_data().get_event_name())
	if (event.get_data().get_event_name() == "footstep"):		
		footstep_audio.play()

func _ready():
	var spineboy = $Spineboy
	spineboy.connect("animation_started", self, "_animation_started")
	spineboy.connect("animation_interrupted", self, "_animation_interrupted")
	spineboy.connect("animation_ended", self, "_animation_ended")
	spineboy.connect("animation_completed", self, "_animation_completed")
	spineboy.connect("animation_disposed", self, "_animation_disposed")
	spineboy.connect("animation_event", self, "_animation_event")
	
	var animation_state = spineboy.get_animation_state()
	animation_state.set_animation("jump", false, 0)
	animation_state.add_animation("walk", 0, true, 0)
	animation_state.add_animation("run", 2, true, 0)
		
	pass
