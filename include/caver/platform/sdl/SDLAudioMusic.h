// SDL3 logical audio stream player with automatic hot-plug device migration.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_PLATFORM_SDL_SDLAUDIOMUSIC_H
#define CAVER_PLATFORM_SDL_SDLAUDIOMUSIC_H

#if defined(CAVER_DESKTOP) && !defined(CAVER_ORIGINAL) && !defined(__ANDROID__)

struct SDL_AudioStream;

namespace Caver {
namespace Platform {
namespace SDL {

class AudioStreamPlayer {
public:
    AudioStreamPlayer();
    ~AudioStreamPlayer();

    AudioStreamPlayer(const AudioStreamPlayer&) = delete;
    AudioStreamPlayer& operator=(const AudioStreamPlayer&) = delete;

    // Opens a stream bound to SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK.
    bool Open(int freq, int channels, int formatBits = 16, bool isFloat = false);
    void Close();

    bool IsOpen() const { return m_stream != nullptr; }

    bool PutData(const void* data, int numBytes);
    bool SetGain(float gain);
    bool SetFrequencyRatio(float ratio);

    bool Pause();
    bool Resume();
    bool Clear();

    int GetQueuedBytes() const;

    SDL_AudioStream* Handle() const { return m_stream; }

private:
    SDL_AudioStream* m_stream;
};

} // namespace SDL
} // namespace Platform
} // namespace Caver

#endif // CAVER_DESKTOP && !CAVER_ORIGINAL && !__ANDROID__

#endif // CAVER_PLATFORM_SDL_SDLAUDIOMUSIC_H
