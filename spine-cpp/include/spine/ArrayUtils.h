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

#ifndef Spine_ContainerUtil_h
#define Spine_ContainerUtil_h

#include <spine/Extension.h>
#include <spine/Array.h>
#include <spine/SpineObject.h>
#include <spine/SpineString.h>

#include <assert.h>

namespace spine {
	class SP_API ArrayUtils : public SpineObject {
	public:
		/// Finds an item by comparing each item's name.
		/// It is more efficient to cache the results of this method than to call it multiple times.
		/// @return May be NULL.
		template<typename T>
		static T *findWithName(Array<T *> &items, const String &name) {
			assert(name.length() > 0);

			for (size_t i = 0; i < items.size(); ++i) {
				T *item = items[i];
				if (item->getName() == name) {
					return item;
				}
			}

			return NULL;
		}

		/// @return -1 if the item was not found.
		template<typename T>
		static int findIndexWithName(Array<T *> &items, const String &name) {
			assert(name.length() > 0);

			for (size_t i = 0, len = items.size(); i < len; ++i) {
				T *item = items[i];
				if (item->getName() == name) {
					return static_cast<int>(i);
				}
			}

			return -1;
		}

		/// Finds an item by comparing each item's name.
		/// It is more efficient to cache the results of this method than to call it multiple times.
		/// @return May be NULL.
		template<typename T>
		static T *findWithDataName(Array<T *> &items, const String &name) {
			assert(name.length() > 0);

			for (size_t i = 0; i < items.size(); ++i) {
				T *item = items[i];
				if (item->getData().getName() == name) {
					return item;
				}
			}

			return NULL;
		}

		/// @return -1 if the item was not found.
		template<typename T>
		static int findIndexWithDataName(Array<T *> &items, const String &name) {
			assert(name.length() > 0);

			for (size_t i = 0, len = items.size(); i < len; ++i) {
				T *item = items[i];
				if (item->getData().getName() == name) {
					return static_cast<int>(i);
				}
			}

			return -1;
		}

		template<typename T>
		static void deleteElements(Array<T *> &items) {
			for (int i = (int) items.size() - 1; i >= 0; i--) {
				T *item = items[i];

				delete item;

				items.removeAt(i);
			}
		}

	private:
		// ctor, copy ctor, and assignment should be private in a Singleton
		ArrayUtils();

		ArrayUtils(const ArrayUtils &);

		ArrayUtils &operator=(const ArrayUtils &);
	};
}

#endif /* Spine_ContainerUtil_h */
