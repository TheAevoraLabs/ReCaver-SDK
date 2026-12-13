#ifndef CAVER_TEXTURELIBRARY_H
#define CAVER_TEXTURELIBRARY_H

#include "caver/core/NativeLayout.h"
#include <string>
#include <map>
#include <vector>
#include <boost/intrusive_ptr.hpp>
#include "Texture.h"

namespace Caver {

namespace Proto {
class Texture;
}

class TextureLibrary : public TextureDelegate {
public:
    static TextureLibrary* sharedLibrary();
    static void SetSharedLibrary(TextureLibrary* library);
#if defined(RUBY_CAVER) && RUBY_CAVER
    static TextureLibrary* ExchangeEditorLibrary(TextureLibrary* library);
#endif

    TextureLibrary();
    virtual ~TextureLibrary();

    boost::intrusive_ptr<Texture> TextureForName(const std::string& name, bool flag);
    void SetTextureForName(const std::string& name, const boost::intrusive_ptr<Texture>& texture);
    boost::intrusive_ptr<Texture> TextureFromProtobufMessage(const Proto::Texture& message, bool flag);
    void LoadTextureAtlasWithName(const std::string& name);

    void ReloadTextures(bool flag);
    void Clear();
    void PurgeTexturesIfNecessary();
    void PumpPendingUploads(double budgetMs = 2.0);

    void TextureLoaded(Texture* texture) override;
    void TextureUnloaded(Texture* texture) override;

    void RefreshUnusedTexturesList();
    // Golden 0x551A24 (180 B)
    void GetAllTextures(std::vector<boost::intrusive_ptr<Texture>>* textures);
    std::vector<boost::intrusive_ptr<Texture>> GetAllTextures() const;
    int TotalByteSize();
    void PrintMemoryUsageStats();

private:
    static TextureLibrary* s_sharedLibrary;
#if defined(CAVER_EXPT)
    struct TexturesMap;
    TexturesMap* m_texturesPtr; // +8
    char _pad_map[16];          // +16
public:
    std::map<std::string, boost::intrusive_ptr<Texture>>& GetTexturesMap();
    const std::map<std::string, boost::intrusive_ptr<Texture>>& GetTexturesMap() const;
private:
#else
    std::map<std::string, boost::intrusive_ptr<Texture>> m_textures; // +8..+31
#endif

public:
    bool _field32;    // +32
    bool _field33;    // +33
    char _pad34[2];   // +34..+35
    int _field36;     // +36..+39 — running byte total of the resident top-level
                      // textures: TextureLoaded adds Texture::m_field104 (+104)
                      // and TextureUnloaded subtracts it, both only when the
                      // texture has no parent (0x5517C4 / 0x5517E4)
    int _field40;     // +40..+43
    char _pad44[4];   // +44..+47

private:
    std::vector<Texture*> m_unusedTextures; // +48..+71
};

#if defined(CAVER_EXPT) || !defined(_MSC_VER)
static_assert(offsetof(TextureLibrary, _field32) == CAVER_LAYOUT_VALUE(32, 16), "_field32 must be at offset 32");
static_assert(offsetof(TextureLibrary, _field33) == CAVER_LAYOUT_VALUE(33, 17), "_field33 must be at offset 33");
static_assert(offsetof(TextureLibrary, _field40) == CAVER_LAYOUT_VALUE(40, 24), "_field40 must be at offset 40");
#endif

} // namespace Caver

#endif // CAVER_TEXTURELIBRARY_H
