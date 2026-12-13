#ifndef CAVER_PROTO_COMPONENT_EXTENSIONS_H
#define CAVER_PROTO_COMPONENT_EXTENSIONS_H

namespace google { namespace protobuf { namespace internal { class ExtensionSet; } } }

namespace Caver {
namespace Proto { class Component; }

// Use the generated Component's real ExtensionSet. Keeping this bridge
// out of line also avoids importing older protobuf shape declarations.
const google::protobuf::internal::ExtensionSet* ComponentExtensions(const Proto::Component& message);
google::protobuf::internal::ExtensionSet* ComponentExtensions(Proto::Component* message);
}

#endif
