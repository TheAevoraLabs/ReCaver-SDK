#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
: "${ANDROID_NDK_HOME:?Set Android NDK path}"
: "${BOOST_INCLUDE_DIR:?Set matching engine Boost include directory}"
host_tag="${NDK_HOST_TAG:-linux-x86_64}"
clang="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/$host_tag/bin/clang++"
common=(-std=c++14 -Wno-deprecated-declarations -Wno-invalid-offsetof -Iinclude -isystem "$BOOST_INCLUDE_DIR" -fsyntax-only)
for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    "$clang" --target="$target" "${common[@]}" -DCAVER_ORIGINAL tests/android_original_headers.cpp
    "$clang" --target="$target" "${common[@]}" -DCAVER_MOD_SUPPORT tests/android_texture_layout.cpp
    echo "PASS: $target original header assertions and native Texture declaration"
done
stock=-DCAVER_SDK_STOCK_1413_ARMV7_TEXTURE_LAYOUT
"$clang" --target=armv7a-linux-androideabi24 "${common[@]}" -DCAVER_ORIGINAL "$stock" tests/android_texture_layout.cpp
echo "PASS: original ARMv7 Texture opt-in"
for mode in arm64 modern; do
    if [[ "$mode" == arm64 ]]; then
        target=aarch64-linux-android24
        flag=-DCAVER_ORIGINAL
    else
        target=armv7a-linux-androideabi24
        flag=-DCAVER_MOD_SUPPORT
    fi
    if err=$("$clang" --target="$target" "${common[@]}" "$flag" "$stock" tests/android_texture_layout.cpp 2>&1); then
        echo "FAIL: illegal stock layout accepted ($mode)" >&2
        exit 1
    fi
    grep -q 'Stock ARMv7 Texture layout requires' <<<"$err"
    echo "PASS: illegal Texture opt-in refused ($mode)"
done
for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    "$clang" --target="$target" "${common[@]}" -DCAVER_MOD_SUPPORT tests/android_kiwi_layout.cpp
    echo "PASS: $target unchanged SDK BindingValue and CameraController declarations"
done
core=-DCAVER_SDK_STOCK_1413_ARMV7_CORE_LAYOUT
"$clang" --target=armv7a-linux-androideabi24 "${common[@]}" -DCAVER_ORIGINAL "$core" tests/android_kiwi_layout.cpp
echo "PASS: original ARMv7 core layout opt-in"
for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    if err=$("$clang" --target="$target" "${common[@]}" -DCAVER_MOD_SUPPORT "$core" tests/android_kiwi_layout.cpp 2>&1); then
        echo "FAIL: illegal stock core layout accepted ($target)" >&2
        exit 1
    fi
    grep -q 'Stock ARMv7 core layout requires' <<<"$err"
done

for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    "$clang" --target="$target" "${common[@]}" -DCAVER_MOD_SUPPORT tests/android_media_headers.cpp
    echo "PASS: $target additive Android media declarations and preserved class sizes"
done

for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    for mode in -DCAVER_ORIGINAL -DCAVER_MOD_SUPPORT; do
        "$clang" --target="$target" "${common[@]}" "$mode" tests/android_combat_layout.cpp
        echo "PASS: $target native combat layout ($mode)"
    done
done
combat=-DCAVER_SDK_STOCK_1413_ARMV7_COMBAT_LAYOUT
"$clang" --target=armv7a-linux-androideabi24 "${common[@]}" -DCAVER_ORIGINAL "$combat" tests/android_combat_layout.cpp
echo "PASS: original ARMv7 combat opt-in"
for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    if err=$("$clang" --target="$target" "${common[@]}" -DCAVER_MOD_SUPPORT "$combat" tests/android_combat_layout.cpp 2>&1); then
        echo "FAIL: illegal stock combat layout accepted ($target)" >&2; exit 1
    fi
    grep -q 'Stock ARMv7 combat layout requires' <<<"$err"
done
for target in armv7a-linux-androideabi24 aarch64-linux-android24; do
    for mode in -DCAVER_ORIGINAL -DCAVER_MOD_SUPPORT; do
        "$clang" --target="$target" "${common[@]}" "$mode" tests/android_scene_layout.cpp
        echo "PASS: $target scene and responder declarations ($mode)"
        "$clang" --target="$target" "${common[@]}" "$mode" tests/android_overlay_layout.cpp
        echo "PASS: $target native overlay layout ($mode)"
    done
done

"$clang" --target=armv7a-linux-androideabi24 "${common[@]}" -DCAVER_ORIGINAL \
    "$stock" "$core" "$combat" tests/android_stock_scene.cpp
echo "PASS: combined stock ARMv7 scene, camera, texture and combat headers"
