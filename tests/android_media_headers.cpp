#include <caver/core/AssetRangeReader.h>
#include <caver/render/video/AndroidVideoDecoder.h>
#include <type_traits>
static_assert(sizeof(Caver::AssetRangeReader) == sizeof(void*), "range reader remains one owning pointer");
#if defined(__ANDROID__)
using Range = Caver::AssetRangeReader;
using Video = Caver::AndroidVideoDecoder;
static_assert(std::is_same<decltype(&Range::DuplicateAndroidDescriptor), int(Range::*)(int64_t*) const>::value, "range descriptor signature");
static_assert(std::is_same<decltype(&Video::MarkTextureBound), void(*)(Caver::Texture*)>::value, "texture bound signature");
static_assert(std::is_same<decltype(&Video::Schedule), void(*)(float)>::value, "schedule signature");
static_assert(std::is_same<decltype(&Video::SuspendAll), void(*)()>::value, "suspend signature");
#if defined(__arm__)
static_assert(sizeof(Video)==112, "preserve ARMv7 decoder ABI");
#elif defined(__aarch64__)
static_assert(sizeof(Video)==160, "preserve ARM64 decoder ABI");
#endif
#endif
