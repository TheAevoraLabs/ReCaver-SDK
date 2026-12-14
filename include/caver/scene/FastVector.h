// Caver::FastVector<T>, a minimal growable array
// used for group membership and scene object lists. Layout recovered
// from SceneObject::IsInHiddenGroup / HasGroup / RemoveGroup in
// libswordigo.so (1.4.13): element count (int) at +0, element array
// pointer at +8. ARM32 Resize and PushBack confirm capacity at +4.
#ifndef CAVER_FASTVECTOR_H
#define CAVER_FASTVECTOR_H

#include <functional>
#include <limits>
#include <stdexcept>
#include <string>

namespace Caver {

class SceneObjectGroup;

template <typename T>
class FastVector {
public:
    // Frees the element buffer (proven by Caver::SceneObjectGroup's
    // destructor: after its RemoveAllObjects body, the buffer is
    // delete[]'d in member-teardown position, before the +56
    // shared_ptr member is released). Added by the core slice.
    ~FastVector() { delete[] m_items; }

    // Zeroes count/capacity/items (proven by SceneObjectGroup's ctor,
    // which zeroes the whole +72..+88 span with vector stores).
    // The non-trivial destructor also explains why following members
    // pack into this class's tail padding in the golden layouts.
    // Added by the core slice.
    FastVector() : m_count(0), m_capacity(0), m_items(nullptr) {}

    void RemoveObject(const T& item) {
        for (int i = 0; i < m_count; ++i) {
            if (m_items[i] == item) {
                for (int j = i; j < m_count - 1; ++j) {
                    m_items[j] = m_items[j + 1];
                }
                --m_count;
                return;
            }
        }
    }

    void InsertObjectAtIndex(int index, const T& item) {
        if (m_count >= m_capacity) {
            int newCapacity = 2 * m_capacity <= 10 ? 10 : 2 * m_capacity;
            if (m_count > newCapacity)
                m_count = newCapacity;
            if (m_capacity != newCapacity) {
                T* newItems = new T[newCapacity];
                for (int i = 0; i < m_count; ++i)
                    newItems[i] = m_items[i];
                delete[] m_items;
                m_items = newItems;
                m_capacity = newCapacity;
            }
        }
        if (index < 0) index = 0;
        if (index > m_count) index = m_count;
        for (int i = m_count; i > index; --i) {
            m_items[i] = m_items[i - 1];
        }
        m_items[index] = item;
        ++m_count;
    }

    void AddObject(const T& item) {
        if (m_count >= m_capacity) {
            int newCapacity = 2 * m_capacity <= 10 ? 10 : 2 * m_capacity;
            if (m_count > newCapacity)
                m_count = newCapacity;
            if (m_capacity != newCapacity) {
                T* newItems = new T[newCapacity];
                for (int i = 0; i < m_count; ++i)
                    newItems[i] = m_items[i];
                delete[] m_items;
                m_items = newItems;
                m_capacity = newCapacity;
            }
        }
        m_items[m_count] = item;
        ++m_count;
    }

    // ARM32 0x373730 (Vector2) and 0x373162 (PointLight): minimum ten,
    // then double only when the occupied range reaches capacity.
    void PushBack(const T& item) {
        if (m_count >= m_capacity) {
            if (m_capacity > std::numeric_limits<int>::max() / 2)
                throw std::length_error("FastVector capacity overflow");
            const int capacity = m_capacity <= 5 ? 10 : 2 * m_capacity;
            // Retain a copy only when the argument would dangle across Resize.
            // The original does not support an aliased input on growth.
            const std::less<const T*> less;
            if (m_items && !less(&item, m_items) &&
                less(&item, m_items + m_capacity)) {
                const T value(item);
                Resize(capacity);
                m_items[m_count] = value;
                ++m_count;
                return;
            }
            Resize(capacity);
        }
        m_items[m_count] = item;
        ++m_count;
    }

    // ARM32 0x2B763A, 0x2CE944 and 0x2CE950: exact minimum, no shrinking.
    void EnsureMinimumCapacity(int required) {
        if (m_capacity < required)
            Resize(required);
    }

    // ARM32 0x37ADAC: only occupied slots participate.
    bool HasObject(const T& item) {
        for (int i = 0; i < m_count; ++i) {
            if (m_items[i] == item)
                return true;
        }
        return false;
    }

    // ARM32 0x37C892: stable compaction, leave allocated slots alive.
    void RemoveObjectAtIndex(int index) {
        if (index < 0 || index >= m_count)
            return;
        for (int i = index; i + 1 < m_count; ++i)
            m_items[i] = m_items[i + 1];
        --m_count;
    }

    void Resize(int newCapacity) {
        if (m_count > newCapacity)
            m_count = newCapacity;
        if (newCapacity != 0) {
            if (m_capacity != newCapacity) {
                T* newItems = new T[newCapacity];
                if (m_items) {
                    for (int i = 0; i < m_count; ++i)
                        newItems[i] = m_items[i];
                    delete[] m_items;
                }
                m_capacity = newCapacity;
                m_items = newItems;
            }
        } else {
            if (m_items) {
                delete[] m_items;
                m_items = nullptr;
            }
            m_capacity = 0;
        }
    }

    int m_count;    // +0
    int m_capacity; // +4
    T* m_items;     // +8
};

static_assert(sizeof(FastVector<void*>) == sizeof(void*) + 2 * sizeof(int),
              "FastVector layout must remain two counters and one pointer");

} // namespace Caver

#endif
