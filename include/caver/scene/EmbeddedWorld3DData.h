#ifndef CAVER_EMBEDDEDWORLD3DDATA_H
#define CAVER_EMBEDDEDWORLD3DDATA_H

#include <cstddef>
#include <string>

namespace Caver {
namespace EmbeddedWorld3DData {

// Fallback embedded bytes for wt_gen.scl (declarative 3D world templates).
const unsigned char* WtGenSclData();
size_t WtGenSclSize();
std::string WtGenSclString();

// Fallback embedded bytes for moc_3d.scl (binary Proto::ObjectLibrary containing masterofchaos_3d).
const unsigned char* Moc3dSclData();
size_t Moc3dSclSize();

// Fallback embedded bytes for hiro3d.scl (binary Proto::ObjectLibrary containing hiro3d).
const unsigned char* Hiro3dSclData();
size_t Hiro3dSclSize();

// Fallback embedded bytes for monsters3d.scl (binary Proto::ObjectLibrary for 3D mob AI).
const unsigned char* Monsters3dSclData();
size_t Monsters3dSclSize();

} // namespace EmbeddedWorld3DData
} // namespace Caver

#endif // CAVER_EMBEDDEDWORLD3DDATA_H
