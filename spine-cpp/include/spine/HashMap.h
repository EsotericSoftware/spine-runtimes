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

#ifndef Spine_HashMap_h
#define Spine_HashMap_h

#include <spine/Array.h>
#include <spine/SpineObject.h>

// Required for new with line number and file name in MSVC
#ifdef _MSC_VER
#pragma warning(disable : 4291)

#pragma warning(disable : 4251)

#endif

namespace spine {
	template<typename K, typename V>
	class HashMap : public SpineObject {
	private:
		class Entry;

	public:
		class Pair {
		public:
			explicit Pair(K &k, V &v) : key(k), value(v) {
			}

			K &key;
			V &value;
		};

		class Entries {
		public:
			friend class HashMap;

			explicit Entries(Entry *entry) : _hasChecked(false) {
				_start.next = entry;
				_entry = &_start;
			}

			Pair next() {
				assert(_entry);
				assert(_hasChecked);
				_entry = _entry->next;
				Pair pair(_entry->_key, _entry->_value);
				_hasChecked = false;
				return pair;
			}

			bool hasNext() {
				_hasChecked = true;
				return _entry->next;
			}

		private:
			bool _hasChecked;
			Entry _start;
			Entry *_entry;
		};

		HashMap() : _head(NULL), _size(0) {
		}

		~HashMap() {
			clear();
		}

		void clear() {
			for (Entry *entry = _head; entry != NULL;) {
				Entry *next = entry->next;
				delete entry;
				entry = next;
			}
			_head = NULL;
			_size = 0;
		}

		size_t size() {
			return _size;
		}

		void put(const K &key, const V &value) {
			Entry *entry = find(key);
			if (entry) {
				entry->_key = key;
				entry->_value = value;
			} else {
				entry = new (__FILE__, __LINE__) Entry();
				entry->_key = key;
				entry->_value = value;

				Entry *oldHead = _head;

				if (oldHead) {
					_head = entry;
					oldHead->prev = entry;
					entry->next = oldHead;
				} else {
					_head = entry;
				}
				_size++;
			}
		}

		bool addAll(Array<K> &keys, const V &value) {
			size_t oldSize = _size;
			for (size_t i = 0; i < keys.size(); i++) {
				put(keys[i], value);
			}
			return _size != oldSize;
		}

		bool containsKey(const K &key) {
			return find(key) != NULL;
		}

		bool remove(const K &key) {
			Entry *entry = find(key);
			if (!entry) return false;

			Entry *prev = entry->prev;
			Entry *next = entry->next;

			if (prev)
				prev->next = next;
			else
				_head = next;
			if (next) next->prev = entry->prev;

			delete entry;
			_size--;

			return true;
		}

		V operator[](const K &key) {
			Entry *entry = find(key);
			if (entry)
				return entry->_value;
			else {
				assert(false);
				return 0;
			}
		}

		Entries getEntries() const {
			return Entries(_head);
		}

	private:
		Entry *find(const K &key) {
			for (Entry *entry = _head; entry != NULL; entry = entry->next) {
				if (entry->_key == key) return entry;
			}
			return NULL;
		}

		class SP_API Entry : public SpineObject {
		public:
			K _key;
			V _value;
			Entry *next;
			Entry *prev;

			Entry() : next(NULL), prev(NULL) {
			}
		};

		Entry *_head;
		size_t _size;
	};
}

#endif /* Spine_HashMap_h */
