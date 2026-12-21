# Compiling Native Mods

## 1. C11 Mod (`ProHook.h`)

```bash
cd examples/c/prohook_c_mod
make
```

Or cross-compile for Android `arm64-v8a`:

```bash
$ANDROID_NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android24-clang \
  -O2 -std=c11 -fPIC -shared -I../../../include \
  src/prohook_mod.c -o libprohook_c_mod.so
```

## 2. C++14 Mod (`Combatch Combat+`)

```bash
cd examples/cpp/combatch_combat_plus
make
```

Or with CMake:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

*(Note: Engine headers use `C++14` (`-std=gnu++14`) and `boost::intrusive_ptr` / `boost::shared_ptr`.)*

## 3. Rust `cdylib` Mod (`hello_recaver`)

```bash
cd examples/rust/hello_recaver
cargo build --release
```

On Android, link against `libswordigo.so` or resolve `ProHook*` symbols dynamically (or via `cdylib` link flags).

## 4. Windows and Lua

Use x64 clang-cl and the matching MSVC ABI/LLVM libc++ toolchain when using C++
engine objects. See [the Windows ABI and RCS guide](WINDOWS-ABI.md) before choosing
an engine binding strategy. A source mod targeting several systems must produce
a separate native binary for each ABI. Pure Lua mods use the packaged
[sample script](../examples/lua/engine-info); no native compiler is needed.
