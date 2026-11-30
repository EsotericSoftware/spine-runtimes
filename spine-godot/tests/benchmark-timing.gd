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

extends SceneTree

const Capture = preload("../example-v4/examples/17-interactive-benchmark/timing_capture.gd")

func _init():
	var capture = Capture.new()
	capture.reset(0, 3, 5)
	assert(not capture.advance(0, 0))
	assert(not capture.advance(3100000, 900))
	assert(capture.frame_samples.is_empty(), "exclude long startup frame crossing warm-up boundary")
	assert(not capture.advance(3110000, 2))
	assert(capture.frame_samples == [10.0] and capture.cpu_samples == [2.0])
	assert(not capture.advance(5600000, 3))
	assert(capture.advance(8100000, 4))
	assert(capture.result.frames == 3 and is_equal_approx(capture.result.seconds, 5))
	assert(capture.result.frame_ms.worst == 2500 and capture.result.frame_ms.p95 == 2500)
	assert(not capture.advance(9100000, 99) and capture.result.frames == 3, "completed captures remain stable")
	capture.reset(0, 0, 0.025)
	assert(capture.result.is_empty() and capture.cpu_samples.is_empty())
	assert(not capture.advance(0, 0))
	assert(not capture.advance(10000, 1))
	assert(capture.advance(30000, 3))
	assert(capture.result.frame_ms.mean == 15 and capture.result.frame_ms.median == 15)
	assert(capture.result.cpu_update_ms.mean == 2 and capture.result.cpu_update_ms.median == 2)
	assert(capture.result.frame_ms.p95 == 20 and capture.result.frame_ms.worst == 20)
	assert(is_equal_approx(capture.result.fps, 1000.0 / 15))
	print("Spine benchmark timing regression passed.")
	quit()
