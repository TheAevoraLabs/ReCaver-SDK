// Recovered from libswordigo.so (1.4.13) evidence — see
// docs/CORE_HEADERS.md and the components slice board.
// Completed by the components slice (run 3): the three classes'
// bodies are plain std::map / std::vector operations in the golden
// (the tree walks in RegisterComponentInterface / IsInterfacesManaged
// / ManageInterface are libc++ __tree internals), with these layouts:
//   ComponentCollection: a std::vector<intrusive_ptr<Component>>
//     alone at +0 (24 bytes) — AddComponent is its push_back.
//   ComponentManager: a std::map<long, ComponentCollection*> —
//     node value (the collection POINTER) sits at node+40; entries
//     inserted by ManageInterface start null and are materialised by
//     ComponentCollectionForInterface. (This supersedes the earlier
//     {begin,end} stub struct, which was the vector's head misread
//     as the whole class.)
//   ComponentFactory: the creators map (tree header at +0) plus a
//     std::vector<std::string> of registered names at +24.
#ifndef CAVER_COMPONENTMANAGER_H
#define CAVER_COMPONENTMANAGER_H

#include <map>
#include <set>
#include <string>
#include <vector>
#include <boost/function.hpp>
#include <boost/intrusive_ptr.hpp>

#include "Component.h"

namespace Caver {

class PortalComponent;

class ComponentCollection {
public:
    using Slot = boost::intrusive_ptr<Component>;

    template<typename T>
    struct Collection {
        struct const_iterator {
            const ComponentCollection* owner = nullptr;
            const Slot* current = nullptr;

            void SkipOrphans() {
                if (!owner)
                    return;
                const auto& items = owner->m_components;
                const Slot* const end = items.empty()
                    ? items.data() : items.data() + items.size();
                while (current != end && (!*current || !(*current)->m_object))
                    ++current;
            }

            void increment() {
                ++current;
                SkipOrphans();
            }

            const_iterator& operator++() {
                increment();
                return *this;
            }

            bool operator!=(const const_iterator& other) const {
                return current != other.current;
            }

            T operator*() const {
                return static_cast<T>(current->get());
            }
        };

        Collection() = default;

        // ARM32 representative 0x3777F0. The first iterator skips
        // detached components, then snapshots the current end.
        explicit Collection(ComponentCollection* collection)
            : m_f0(collection), m_f8(collection), m_f24(collection)
        {
            if (!collection)
                return;
            auto& items = collection->m_components;
            const_iterator first{collection, items.data()};
            first.SkipOrphans();
            const Slot* const last = items.empty()
                ? items.data() : items.data() + items.size();
            // Legacy ABI field names/types are retained for existing SDK
            // clients. New callers iterate the actual intrusive_ptr slots.
            m_begin = reinterpret_cast<T*>(const_cast<Slot*>(first.current));
            m_end = reinterpret_cast<T*>(const_cast<Slot*>(last));
        }

        const_iterator begin() const {
            return {static_cast<const ComponentCollection*>(m_f8),
                    reinterpret_cast<const Slot*>(m_begin)};
        }

        const_iterator end() const {
            return {static_cast<const ComponentCollection*>(m_f24),
                    reinterpret_cast<const Slot*>(m_end)};
        }

        void* m_f0 = nullptr;
        void* m_f8 = nullptr;
        T* m_begin = nullptr;
        void* m_f24 = nullptr;
        T* m_end = nullptr;
    };

    void AddComponent(Component* component);
    void Purge();
    void PurgeInactive();

    std::vector<boost::intrusive_ptr<Component>> m_components;   // +0
};

class ComponentManager {
public:
    ComponentManager();
    ~ComponentManager();

    void Purge();
    void PurgeInactive();
    // Called by Component::RegisterInterface (a plain tail call in
    // the golden binary: manager, interfaceId, component). Adds the
    // component only when the interface is already managed.
    void RegisterComponentInterface(long interfaceId, Component* component);
    bool IsInterfacesManaged(long interfaceId);
    ComponentCollection* ComponentCollectionForInterface(long interfaceId);
    void ManageInterface(long interfaceId);
    template<typename T>
    ComponentCollection::Collection<T*> ComponentsWithInterface() {
        return ComponentsWithInterface<T>(T::Interface());
    }

    template<typename T>
    ComponentCollection::Collection<T*> ComponentsWithInterface(long interfaceId) {
        return ComponentCollection::Collection<T*>(ComponentCollectionForInterface(interfaceId));
    }

    std::set<long> m_managedInterfaces;                 // +0 (24 bytes)
    std::map<long, ComponentCollection*> m_collections; // +24 (24 bytes)
};

// Preserve the existing strong PortalComponent overload in the native ABI.
template<>
ComponentCollection::Collection<PortalComponent*> ComponentManager::ComponentsWithInterface<PortalComponent>();

static_assert(sizeof(ComponentCollection::Collection<Component*>) == 5 * sizeof(void*),
              "ComponentCollection range must keep its five-word layout");
static_assert(sizeof(ComponentCollection::Collection<Component*>::const_iterator) == 2 * sizeof(void*),
              "ComponentCollection iterator must keep its two-word layout");

class ComponentFactory {
public:
    static ComponentFactory* sharedManager();
    ~ComponentFactory();

    void RegisterComponentClass(const std::string& className,
                                boost::function<Component*()> creator);
    Component* NewComponentWithClassName(const std::string& className);

    std::map<std::string, boost::function<Component*()>> m_creators;  // +0
    std::vector<std::string> m_classNames;                            // +24 in the golden
};

class DefaultComponents {
public:
    static void RegisterAll();
};

} // namespace Caver

#endif
