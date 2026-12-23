# ReTrace native service (development)
ReTrace is an independently distributed offline replay plugin, not WGC.
Consumers include caver/replay/ReplayService.h and use the native service
registry in caver/mod/NativeServices.h. Query caver.replay version 1 and the
minimum table size immediately before each use. A missing provider is a valid
optional-dependency state; do not pin a host executable hash or require Waygate.
Calls run on the game thread; borrowed pointers are valid only during calls.
Unsubscribe lifecycle callbacks before unloading. Do not pass C++ objects over
the service ABI. During replay, embedding plugins must suspend their own live
game mutations and resume on close. The GUI uses the same service.
The scene observation/presentation bridge is a separately negotiated internal
engine capability (descriptor revision 2), not the version of the replay API.
Native Linux recording, seeking, interpolation and isolated scene playback
have been verified; full Windows/Android UI, arbitrary custom model/script
state, audio parity and BOOT consumption are not yet qualified for distribution.
