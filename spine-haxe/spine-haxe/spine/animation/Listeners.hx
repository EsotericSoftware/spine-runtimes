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

package spine.animation;

/**
 * Manages a collection of listeners for TrackEntry events.
 */
class Listeners {
	private var _listeners:Array<TrackEntry->Void>;

	public var listeners(get, never):Array<TrackEntry->Void>;

	private function get_listeners():Array<TrackEntry->Void> {
		return _listeners;
	}

	public function new() {
		_listeners = new Array<TrackEntry->Void>();
	}

	/** Invoked when this entry has been set as the current entry. spine.animation.Listeners.end(TrackEntry) will occur when this entry will no
	 * longer be applied. */
	public function invoke(entry:TrackEntry) {
		for (listener in _listeners) {
			listener(entry);
		}
	}

	public function add(listener:TrackEntry->Void):Void {
		if (listener == null)
			throw new SpineException("listener cannot be null.");
		var indexOf:Int = _listeners.indexOf(listener);
		if (indexOf == -1)
			_listeners.push(listener);
	}

	public function remove(listener:TrackEntry->Void):Void {
		if (listener == null)
			throw new SpineException("listener cannot be null.");
		var indexOf:Int = _listeners.indexOf(listener);
		if (indexOf != -1)
			_listeners.splice(indexOf, 1);
	}
}

/**
 * Manages a collection of event listeners for TrackEntry events.
 */
class EventListeners {
	private var _listeners:Array<TrackEntry->Event->Void>;

	public var listeners(get, never):Array<TrackEntry->Event->Void>;

	private function get_listeners():Array<TrackEntry->Event->Void> {
		return _listeners;
	}

	public function new() {
		_listeners = new Array<TrackEntry->Event->Void>();
	}

	/** Invoked when this entry's animation triggers an event. This may occur during mixing (after
	 * interrupt(TrackEntry)), see spine.animation.TrackEntry.eventThreshold.
	 *
	 * Because this event is triggered at the end of spine.animation.AnimationState.apply(Skeleton), any animations set in response to
	 * the event won't be applied until the next time the AnimationState is applied. */
	public function invoke(entry:TrackEntry, event:Event) {
		for (listener in _listeners) {
			listener(entry, event);
		}
	}

	public function add(listener:TrackEntry->Event->Void):Void {
		if (listener == null)
			throw new SpineException("listener cannot be null.");
		var indexOf:Int = _listeners.indexOf(listener);
		if (indexOf == -1)
			_listeners.push(listener);
	}

	public function remove(listener:TrackEntry->Event->Void):Void {
		if (listener == null)
			throw new SpineException("listener cannot be null.");
		var indexOf:Int = _listeners.indexOf(listener);
		if (indexOf != -1)
			_listeners.splice(indexOf, 1);
	}
}
