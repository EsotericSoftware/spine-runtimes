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

extends RefCounted

# Frame-start wall-clock intervals, not Godot's smoothed/clamped simulation delta.
# A sample pairs the previous frame's CPU update loop with its complete interval.
var frame_samples: Array[float] = []
var cpu_samples: Array[float] = []
var result: Dictionary = {}
var settle_until_usec := 0
var sample_duration_usec := 0
var previous_usec := -1
var started_usec := -1
var sampled_seconds := 0.0
var completed := false

func reset(now_usec: int, settle_seconds: float, duration_seconds: float):
	frame_samples.clear()
	cpu_samples.clear()
	result.clear()
	settle_until_usec = now_usec + int(settle_seconds * 1000000)
	sample_duration_usec = maxi(1, int(duration_seconds * 1000000))
	previous_usec = -1
	started_usec = -1
	sampled_seconds = 0
	completed = false

func advance(now_usec: int, previous_cpu_ms: float) -> bool:
	var previous := previous_usec
	previous_usec = now_usec
	if completed or previous < settle_until_usec or previous < 0 or now_usec <= previous:
		return false
	if started_usec < 0:
		started_usec = previous
	frame_samples.append((now_usec - previous) / 1000.0)
	cpu_samples.append(previous_cpu_ms)
	sampled_seconds = (now_usec - started_usec) / 1000000.0
	if now_usec - started_usec < sample_duration_usec:
		return false
	completed = true
	result = {"frames": frame_samples.size(), "seconds": sampled_seconds,
		"fps": frame_samples.size() / sampled_seconds,
		"frame_ms": summarize(frame_samples), "cpu_update_ms": summarize(cpu_samples)}
	return true

static func summarize(samples: Array[float]) -> Dictionary:
	if samples.is_empty():
		return {}
	var sorted := samples.duplicate()
	sorted.sort()
	var total := 0.0
	for value in samples:
		total += value
	var middle: int = sorted.size() / 2
	var median: float = sorted[middle]
	if sorted.size() % 2 == 0:
		median = (sorted[middle - 1] + sorted[middle]) * 0.5
	return {"mean": total / samples.size(), "median": median,
		"p95": sorted[maxi(0, ceili(sorted.size() * 0.95) - 1)], "worst": sorted.back()}
