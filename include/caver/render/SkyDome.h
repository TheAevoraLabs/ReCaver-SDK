// CaverEngine Modern 3D Panoramic Sky Dome System.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_SKYDOME_H
#define CAVER_SKYDOME_H

#include "../core/Matrix4.h"
#include "../core/Vector2.h"
#include "../core/Vector3.h"

namespace Caver {

class Camera;
class RenderingContext;
class Texture;

class SkyDome {
public:
    static void Draw(RenderingContext* context, Camera* camera,
                     Texture* texture, float rotationAngle,
                     const Matrix4& screenTransform);

    static void DrawDefault3DSky(RenderingContext* context, Camera* camera,
                                 float timeSeconds);

    static void SetRepeatCount(float count);
    static float GetRepeatCount();

private:
    static void EnsureGeometry(float radius, float repeatU);
};

} // namespace Caver

#endif // CAVER_SKYDOME_H
