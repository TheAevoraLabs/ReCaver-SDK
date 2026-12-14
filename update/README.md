# Aevora Launcher update feed

Aevora Launcher (`in.aevora.launcher`) checks signed beta or stable catalogs served from the SDK's GitHub Pages site. The `gh-pages` branch contains the public feed. The catalog URLs are `/ReCaver-SDK/update/beta/catalog` and `/ReCaver-SDK/update/stable/catalog`.

Approved APKs are attached to immutable [GitHub Releases](https://github.com/TheAevoraLabs/ReCaver-SDK/releases) under `relaunch-<channel>-<sequence>`. The signed catalog names the APK by SHA-256. Release operators upload and verify the APK before replacing a catalog. Local builds do not publish to this feed.

Catalogs appear after the first approved release for each channel.
