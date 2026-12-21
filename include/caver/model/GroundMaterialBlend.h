#ifndef CAVER_GROUNDMATERIALBLEND_H
#define CAVER_GROUNDMATERIALBLEND_H
#if !defined(CAVER_ORIGINAL)
namespace Caver {
class GroundMeshComponent;
class RenderingContext;
class Texture;

namespace GroundMaterialBlend {
bool SetEnabled(GroundMeshComponent&, bool enabled, float width = 100.f);
bool IsEnabled(const GroundMeshComponent&);
float Width(const GroundMeshComponent&);

// Source textures must use repeatable, centre-origin UVs. Links are weak
// and a disabled neighbor supplies albedo without modifying its own draw.
void SetSource(GroundMeshComponent&, Texture* tread, float treadPeriod,
               Texture* face, float facePeriod, float minX, float maxX);
bool Link(GroundMeshComponent&, GroundMeshComponent* left, GroundMeshComponent* right);
void Forget(const GroundMeshComponent&);
class Drawing {
public:
    Drawing(RenderingContext*, const GroundMeshComponent&, bool tread);
    ~Drawing();
    Drawing(const Drawing&) = delete;
    Drawing& operator=(const Drawing&) = delete;
private:
    RenderingContext* m_context = nullptr;
};
} // namespace GroundMaterialBlend
} // namespace Caver
#endif
#endif
