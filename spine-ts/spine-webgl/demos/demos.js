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


$(function () {
	window.onerror = function (message, url, lineNo) {
		alert("Error: " + message + "\n" + "URL: " + url + "\nLine: " + lineNo);
	}

	spineDemos.init();

	var demos = [
		spritesheetsDemo,
		imageChangesDemo,
		transitionsDemo,
		meshesDemo,
		skinsDemo,
		hoverboardDemo,
		additiveBlendingDemo,
		vineDemo,
		stretchymanDemo,
		clippingDemo,
		tankDemo,
		transformsDemo
	];

	var placeholders = document.getElementsByClassName("aspect");

	for (var i = 0; i < demos.length; i++)
		spineDemos.addDemo(demos[i], placeholders[i]);

	function resizeSliders () {
		$(".slider").each(function () {
			$(this).data("slider").resized();
		});
	}

	function windowResized () {
		// Keep canvas from taking up whole screen.
		$(".aspect").each(function () {
			$(this).css("padding-bottom", Math.min(70.14, $(window).height() * 0.75 / $(this).width() * 100) + "%");
		});

		// Swap controls when media query puts text below canvas.
		var below = $("#below").is(':visible');
		$(".demo .description").each(function () {
			var description = $(this);
			var controls = description.children(".controls");
			if (below || description.hasClass("fullsize"))
				description.prepend(controls);
			else
				description.append(controls);
		});

		resizeSliders();
	}
	windowResized();
	$(window).resize(windowResized);

	$(".resize").click(function () {
		var resizeButton = $(this);
		var container = resizeButton.parent();
		var parent = container.parent();
		var overlayLabels = parent.find(".overlay-label");
		var description = parent.children(".description");
		var controls = description.children(".controls");

		container.toggleClass("fullsize");
		resizeButton.toggleClass("checked");

		var offset = parseFloat(overlayLabels.css("bottom"));
		description.toggleClass("fullsize");
		if (description.hasClass("fullsize")) {
			overlayLabels.css("bottom", offset * 1.666);
		} else {
			resizeSliders();
			overlayLabels.css("bottom", offset / 1.666);
		}
		setTimeout(function() {
			windowResized();
		}, 500);
	});

	$(".checkbox-overlay").change(function () {
		$(this).closest(".demo").find(".overlay").toggleClass("overlay-hide");
	});
});
