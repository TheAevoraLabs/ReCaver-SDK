#ifndef CAVER_GAMEOPTIONS_H
#define CAVER_GAMEOPTIONS_H

#include "caver/core/NativeLayout.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>

namespace Caver {

namespace Proto {
class GameOptions;
}

class MusicPlaylist;
class GUIViewLayout;

class GameOptions {
public:
    static boost::shared_ptr<GameOptions> defaultOptions();
    static boost::shared_ptr<GameOptions> sharedOptions();

    GameOptions();
    ~GameOptions();

    void LoadFromFile(const std::string& path);
    void SaveToFile();
    void LoadFromProtobufMessage(const Proto::GameOptions& message);
    void SaveToProtobufMessage(Proto::GameOptions* message) const;

    void ApplyAudioOptions();
    void setMusicEnabled(bool enabled);
    void setSoundEnabled(bool enabled);
    void setMusicVolume(float volume);
    void setSoundVolume(float volume);
    boost::shared_ptr<GUIViewLayout> ControlsLayout() const;
    float controlsScale();
    boost::shared_ptr<MusicPlaylist> PlaylistAtIndex(int index);
    void SetControlsLayout(const boost::shared_ptr<GUIViewLayout>& layout);

    std::string m_filePath;                                     // +0
    std::vector<boost::shared_ptr<MusicPlaylist> > m_playlists; // +24
    bool musicEnabled;                                          // +48
    bool soundEnabled;                                          // +49
    char _pad50[2];                                             // +50
    float musicVolume;                                          // +52
    float soundVolume;                                          // +56
    char _pad60[4];                                             // +60
    boost::shared_ptr<GUIViewLayout> m_layout64;                // +64 (phoneControlsLayout)
    boost::shared_ptr<GUIViewLayout> m_layout80;                // +80 (padControlsLayout)
    bool guidePurchased;                                        // +96
    bool coinDoublerPurchased;                                  // +97
    bool noAdsPurchased;                                        // +98
#if defined(CAVER_ORIGINAL)
    char _pad99[5];                                             // +99 -> 104 (0x68)
#else
    bool useOriginalPauseMenu;                                 // +99, formerly padding
    char _pad100[4];
#endif
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL)
static_assert(sizeof(GameOptions) == CAVER_LAYOUT_VALUE(0x68, 64), "GameOptions size must be 0x68");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(GameOptions) == CAVER_LAYOUT_VALUE(0x68, 64), "GameOptions size must be 0x68");
#endif

} // namespace Caver

#endif // CAVER_GAMEOPTIONS_H
