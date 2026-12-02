// GLB (glTF 2.0 Binary) Ingest Engine for CaverEngine / ReCaver.
// Loads .glb assets, skeletons, and animation tracks into native Caver types.
// Credit: Quantum Creeper / Aevora Labs.
// Research & architecture inspired by sw-glb by raijin.
#ifndef CAVER_GLBLOADER_H
#define CAVER_GLBLOADER_H

#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

struct cgltf_data;
struct cgltf_accessor;
struct cgltf_primitive;
struct cgltf_node;
struct cgltf_animation;
struct cgltf_image;
struct cgltf_texture_view;
struct cgltf_sampler;

namespace Caver {

class KeyframeAnimation;
class Mesh;
class Model;
class Skeleton;
class Texture;

struct GLBFlattenedPrimitive {
    cgltf_primitive* prim;
    cgltf_node* node;
    float worldMatrix[16];
    std::string name;
};

struct GLBNodeInfo {
    std::size_t index;
    std::size_t parent;
    std::string name;
    float localMatrix[16];
    std::size_t firstPrimitive;
    std::size_t primitiveCount;
    std::string extrasJson;
};

class GLBLoader {
public:
    GLBLoader();
    ~GLBLoader();

    bool ReadModelFromFile(const std::string& file);
    // Resolve and read on the resource owner thread. ReadOwnedModel parses
    // immutable bytes and can run before renderer resources are created.
    static std::vector<uint8_t> ReadSourceBytes(const std::string& file, size_t limit);
    bool ReadOwnedModel(std::vector<uint8_t> bytes, const std::string& name);
    bool ReadModelFromMemory(const void* data, size_t size, const std::string& name = "");
    void DestroyModel();

    bool HasSkeleton() const;
    int BoneCount() const;
    int PrimitiveCount() const;
    const std::string& Name() const { return m_name; }

    boost::shared_ptr<Model> CreateModel();
    boost::shared_ptr<Model> CreateModel(std::vector<int>* meshNodes);
    boost::shared_ptr<Mesh> CreateMesh(int meshIndex);
    boost::shared_ptr<Skeleton> CreateSkeleton();

    // Authored skeletal animation and bind pose adapters
    boost::shared_ptr<KeyframeAnimation> CreateAnimationFromFile(const std::string& file);
    boost::shared_ptr<KeyframeAnimation> CreateAnimationByName(const std::string& clipName);
    boost::shared_ptr<KeyframeAnimation> CreateAnimationByIndex(int animIndex);
    boost::shared_ptr<KeyframeAnimation> CreateRestPose();

    std::vector<std::string> AnimationNames() const;
    // Source indices survive flattening and allow editor picks to map back to glTF.
    // Parent and firstPrimitive are SIZE_MAX when absent.
    std::vector<GLBNodeInfo> NodeInfo() const;
    std::vector<std::string> RequiredExtensions() const;

private:
    void CollectNodes(cgltf_node* node, const float* parentMatrix);
    void SetupPrimitives();
    void SetupSkeleton();
    boost::intrusive_ptr<Texture> LoadTextureFromView(const cgltf_texture_view* tv, bool forceOpaqueAlpha = false);
    boost::intrusive_ptr<Texture> GetWhiteTexture();
    int FindAnimationIndex(const std::string& name) const;
    boost::shared_ptr<KeyframeAnimation> BuildSkeletalAnimation(
        const cgltf_animation* animation, bool retargetByName = false);

    std::string m_name;
    std::string m_textureBaseName;
    std::vector<uint8_t> m_buffer;
    cgltf_data* m_data;
    struct Joint {
        const cgltf_node* node;
        const cgltf_accessor* inverseBind;
        size_t bindIndex;
        int parent;
    };
    std::vector<Joint> m_bones;
    std::vector<int> m_skinOffsets;
    std::vector<int> m_rigidBones;
    std::vector<size_t> m_morphOffsets;
    std::vector<float> m_morphDefaults;
    std::vector<GLBFlattenedPrimitive> m_primitives;
    std::map<std::tuple<const cgltf_image*, const cgltf_sampler*, bool>, boost::intrusive_ptr<Texture>> m_embeddedTextures;
    boost::intrusive_ptr<Texture> m_whiteTexture;

};

} // namespace Caver

#endif // CAVER_GLBLOADER_H
