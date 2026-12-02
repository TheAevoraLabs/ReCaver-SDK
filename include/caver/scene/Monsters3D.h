#ifndef CAVER_SCENE_MONSTERS3D_H
#define CAVER_SCENE_MONSTERS3D_H

// Loads 3D monster AI profiles from monsters3d.scl (disk-first, embedded fallback)
// and configures 3D AI + physics on ported mobs in 3D world sessions only.
// Copyright (c) Quantum Creeper / Aevora Labs.

namespace Caver {

class Scene;
class SceneObject;

namespace Monsters3D {

void ConfigureIfMonster3D(Scene& scene, SceneObject& obj);

} // namespace Monsters3D
} // namespace Caver

#endif // CAVER_SCENE_MONSTERS3D_H
