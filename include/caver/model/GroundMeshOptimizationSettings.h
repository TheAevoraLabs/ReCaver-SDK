#pragma once
// Native ReCaver preference. The effective choice is latched for the process
// after DocumentsDirectoryPath is initialized. UI changes only the saved
// next-launch value; never rebuild active meshes from a settings callback.
#if !defined(CAVER_ORIGINAL)
namespace Caver { namespace GroundMeshOptimization {
bool Active();
bool Requested();
bool SaveRequested(bool enabled);
}}
#endif
