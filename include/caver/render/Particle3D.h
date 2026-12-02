#ifndef CAVER_RENDER_PARTICLE3D_H
#define CAVER_RENDER_PARTICLE3D_H

// Lightweight 3D billboard particle pool for running dust and dash sparks.
// Copyright (c) Quantum Creeper / Aevora Labs.

#include "../core/Color.h"
#include "../core/Vector3.h"

namespace Caver {

class Camera;
class RenderingContext;

namespace Particle3D {

void EmitDust(const Vector3& pos, const Vector3& vel,
              float size, float lifetime, const Color& color,
              bool additive = false);

void EmitEx(const Vector3& pos, const Vector3& vel,
            float startSize, float endSize, float lifetime,
            const Color& color, bool additive,
            float gravityY, float drag = 2.6f);

void Update(float dt);
void Draw(RenderingContext* context, Camera* camera);
void Clear();

} // namespace Particle3D
} // namespace Caver

#endif // CAVER_RENDER_PARTICLE3D_H
