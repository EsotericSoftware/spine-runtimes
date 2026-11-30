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

package starlingExamples;

import starling.display.Quad;
import starling.text.TextField;
import starling.core.Starling;
import starling.display.Sprite;

class SceneManager {
	private static var instance:SceneManager;

	private var currentScene:Sprite;

	private function new() {
		// Singleton pattern to ensure only one instance of SceneManager
	}

	public static function getInstance():SceneManager {
		if (instance == null) {
			instance = new SceneManager();
		}
		return instance;
	}

	public function switchScene(newScene:Scene):Void {
		if (currentScene != null) {
			currentScene.dispose();
			currentScene.removeFromParent(true);
		}
		currentScene = newScene;
		starling.core.Starling.current.stage.addChild(currentScene);
		newScene.load();
	}
}

abstract class Scene extends Sprite {
	var juggler = new starling.animation.Juggler();

	public var background:Quad;

	public function new() {
		super();
		var stageWidth = Starling.current.stage.stageWidth;
		var stageHeight = Starling.current.stage.stageHeight;
		background = new Quad(stageWidth, stageHeight, 0x0);
		this.addChild(background);
		Starling.current.juggler.add(juggler);
	}

	abstract public function load():Void;

	public override function dispose():Void {
		juggler.purge();
		Starling.current.juggler.remove(juggler);
		super.dispose();
	}

	public function addText(text:String, x:Int = 10, y:Int = 10) {
		var textField = new TextField(250, 30, text);
		textField.x = x;
		textField.y = y;
		textField.format.color = 0xffffffff;
		addChild(textField);
		return textField;
	}
}
