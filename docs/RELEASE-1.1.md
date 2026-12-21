# ReCaver 1.1 and Waygate 0.2

- [Official Linux, Waygate and Android downloads](https://github.com/TheAevoraLabs/ReCaver-SDK/releases/tag/recaver-1.1-waygate-0.2): Linux x86-64 Nightly 4667 and Light 4668, Windows and Linux x86-64 Waygate 0.2.0, and signed ReLaunch 1.1 (ARM64 + ARMv7, engine 4677).
- [Official Windows engine supplement](https://github.com/TheAevoraLabs/ReCaver-SDK/releases/tag/recaver-1.1-windows): Windows x64 Nightly 4670 and Light 4671. Manual preview; native Windows testing is not equivalent to Wine qualification.
- [Main release SHA-256 checksums](https://github.com/TheAevoraLabs/ReCaver-SDK/releases/download/recaver-1.1-waygate-0.2/SHA256SUMS.txt), [Windows engine checksums](https://github.com/TheAevoraLabs/ReCaver-SDK/releases/download/recaver-1.1-windows/SHA256SUMS.txt).
- [Third-party notices](https://github.com/TheAevoraLabs/ReCaver-SDK/releases/download/recaver-1.1-waygate-0.2/THIRD-PARTY-NOTICES.txt). Retain the product-specific license files included with each distribution. The standalone SDK license remains unchanged.

The signed Android APK is a manual candidate pending native device qualification.
These downloads do not promote automatic update catalogs. Build against the
matching engine and architecture; the public source can move ahead of frozen
binaries. Windows uses the [Windows ABI and RCS contract](WINDOWS-ABI.md).
Linux packages require glibc 2.44 or compatible. For mod authors see
[compile instructions](COMPILING.md), [Lua](LUA.md), and [ZIP packaging](PACKAGING.md).
