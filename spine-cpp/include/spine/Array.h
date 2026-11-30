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

#ifndef Spine_Array_h
#define Spine_Array_h

#include <spine/Extension.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>
#include <assert.h>

namespace spine {
	template<typename T>
	class SP_API Array : public SpineObject {
	public:
		using size_type = size_t;
		using value_type = T;

		Array() : _size(0), _capacity(0), _buffer(NULL) {
		}

		Array(size_t capacity) : _size(0), _capacity(0), _buffer(NULL) {
			ensureCapacity(capacity);
		}

		Array(const Array &inArray) : _size(inArray._size), _capacity(inArray._capacity), _buffer(NULL) {
			if (_capacity > 0) {
				_buffer = allocate(_capacity);
				for (size_t i = 0; i < _size; ++i) {
					construct(_buffer + i, inArray._buffer[i]);
				}
			}
		}

		~Array() {
			clear();
			deallocate(_buffer);
		}

		inline void clear() {
			for (size_t i = 0; i < _size; ++i) {
				destroy(_buffer + (_size - 1 - i));
			}

			_size = 0;
		}

		inline size_t getCapacity() const {
			return _capacity;
		}

		inline size_t size() const {
			return _size;
		}

		inline Array<T> &setSize(size_t newSize, const T &defaultValue) {
			size_t oldSize = _size;
			_size = newSize;
			if (_capacity < newSize) {
				if (_capacity == 0) {
					_capacity = _size;
				} else {
					_capacity = (int) (_size * 1.75f);
				}
				if (_capacity < 8) _capacity = 8;
				_buffer = SpineExtension::realloc<T>(_buffer, _capacity, __FILE__, __LINE__);
			}
			if (oldSize < _size) {
				for (size_t i = oldSize; i < _size; i++) {
					construct(_buffer + i, defaultValue);
				}
			} else {
				for (size_t i = _size; i < oldSize; i++) {
					destroy(_buffer + i);
				}
			}
			return *this;
		}

		inline void ensureCapacity(size_t newCapacity = 0) {
			if (_capacity >= newCapacity) return;
			_capacity = newCapacity;
			_buffer = SpineExtension::realloc<T>(_buffer, newCapacity, __FILE__, __LINE__);
		}

		inline void add(const T &inValue) {
			if (_size == _capacity) {
				// inValue might reference an element in this buffer
				// When we reallocate, the reference becomes invalid.
				// We thus need to create a defensive copy before
				// reallocating.
				T valueCopy = inValue;
				_capacity = (int) (_size * 1.75f);
				if (_capacity < 8) _capacity = 8;
				_buffer = SpineExtension::realloc<T>(_buffer, _capacity, __FILE__, __LINE__);
				construct(_buffer + _size++, valueCopy);
			} else {
				construct(_buffer + _size++, inValue);
			}
		}

		inline void addAll(const Array<T> &inValue) {
			ensureCapacity(this->size() + inValue.size());
			for (size_t i = 0; i < inValue.size(); i++) {
				add(inValue[i]);
			}
		}

		inline void clearAndAddAll(const Array<T> &inValue) {
			ensureCapacity(inValue.size());
			for (size_t i = 0; i < inValue.size(); i++) _buffer[i] = inValue[i];
			_size = inValue.size();
		}

		inline void removeAt(size_t inIndex) {
			assert(inIndex < _size);

			--_size;

			if (inIndex != _size) {
				for (size_t i = inIndex; i < _size; ++i) {
					T tmp(_buffer[i]);
					_buffer[i] = _buffer[i + 1];
					_buffer[i + 1] = tmp;
				}
			}

			destroy(_buffer + _size);
		}

		inline bool contains(const T &inValue) {
			for (size_t i = 0; i < _size; ++i) {
				if (_buffer[i] == inValue) {
					return true;
				}
			}

			return false;
		}

		inline int indexOf(const T &inValue) {
			for (size_t i = 0; i < _size; ++i) {
				if (_buffer[i] == inValue) {
					return (int) i;
				}
			}

			return -1;
		}

		inline T &operator[](size_t inIndex) {
			assert(inIndex < _size);

			return _buffer[inIndex];
		}

		inline const T &operator[](size_t inIndex) const {
			assert(inIndex < _size);

			return _buffer[inIndex];
		}

		inline friend bool operator==(Array<T> &lhs, Array<T> &rhs) {
			if (lhs.size() != rhs.size()) {
				return false;
			}

			for (size_t i = 0, n = lhs.size(); i < n; ++i) {
				if (lhs[i] != rhs[i]) {
					return false;
				}
			}

			return true;
		}

		inline friend bool operator!=(Array<T> &lhs, Array<T> &rhs) {
			return !(lhs == rhs);
		}

		Array &operator=(const Array &inArray) {
			if (this != &inArray) {
				clearAndAddAll(inArray);
			}
			return *this;
		}

		inline T *buffer() {
			return _buffer;
		}

	private:
		size_t _size;
		size_t _capacity;
		T *_buffer;

		inline T *allocate(size_t n) {
			assert(n > 0);

			T *ptr = SpineExtension::calloc<T>(n, __FILE__, __LINE__);

			assert(ptr);

			return ptr;
		}

		inline void deallocate(T *buffer) {
			if (_buffer) {
				SpineExtension::free(buffer, __FILE__, __LINE__);
			}
		}

		inline void construct(T *buffer, const T &val) {
			new (buffer) T(val);
		}

		inline void destroy(T *buffer) {
			buffer->~T();
		}
	};
}

#endif /* Spine_Array_h */
