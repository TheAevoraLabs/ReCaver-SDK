# Compiling Native Mods

Use the matching ReCaver SDK and the target toolchain/ABI. A package can
contain different native libraries for each supported target; see
[PACKAGING.md](PACKAGING.md) for the exact directory names. The examples
below use engine-managed lifecycle symbols and do not require a second
copy of the engine or Lua runtime. See the [stock ARMv7 ABI audit](STOCK-ARMV7-ABI.md)
for stock-specific C++ layout limitations.

## 1. C11 Mod (ProHook)

The C example resolves the optional engine hook API at runtime; it links
only system dependencies, not the engine executable or an external hook
backend. The ReCaver-only tick demonstration stays passive if the exact
host symbol or hook backend is unavailable. It does not hook stock Caver.

On Linux:

```bash
cd examples/c/prohook_c_mod
make
```

Or cross-compile both Android architectures with the NDK (Linux host):

```bash
cd examples/c/prohook_c_mod
T="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin"
for abi in arm64-v8a armeabi-v7a; do
    case "$abi" in
        arm64-v8a) target=aarch64-linux-android24 ;;
        armeabi-v7a) target=armv7a-linux-androideabi24 ;;
    esac
    mkdir -p "libraries/$abi"
    "$T/clang" --target="$target" -O2 -std=c11 -fPIC -shared \
        -I../../../include src/prohook_mod.c -ldl -Wl,--no-undefined \
        -Wl,-z,max-page-size=16384 -o "libraries/$abi/libprohook_c_mod.so"
done
```

On Windows, open the matching x64 Visual Studio developer PowerShell
(with LLVM/clang-cl and the Windows SDK installed), then:

```powershell
cd examples/c/prohook_c_mod
New-Item -ItemType Directory -Force libraries/windows-x64 | Out-Null
clang-cl /nologo /TC /O2 /MT /LD /I../../../include src/prohook_mod.c /link /OUT:libraries/windows-x64/prohook_c_mod.dll
```

The Windows example requires the exact symbol resolver; it does not rely
on Itanium names or fuzzy RCS matching. The exact bindings still need
runtime qualification against the intended host build.

## 2. C++14 Mod (Combatch Combat+)

This example calls actual internal C++ engine objects and events. It is
not the portable pure-C binding strategy. Compile with matching
Clang/libc++, and supply the engine's compatible Boost headers.
The SDK checkout does not vendor Boost or libc++.

```bash
cd examples/cpp/combatch_combat_plus
make BOOST_INCLUDE_DIR=/path/to/CaverEngine/thirdparty/boost
```

Or with CMake:

```bash
cmake -S . -B build -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release \
    -DBOOST_INCLUDE_DIR=/path/to/CaverEngine/thirdparty/boost
cmake --build build -j
```

Both example build configurations define `CAVER_MOD_SUPPORT=1`, which is
required to get actual event functions rather than the parity no-op stubs.
Do not define `CAVER_ORIGINAL` for this native ReCaver example. A Linux
module with host symbols resolved at runtime requires the matching engine
exports and C++ ABI; a successful link alone is not a runtime test.

The direct-C++ CMake example intentionally does not pretend to provide a
Windows import library or exact RCS bindings. A Windows C++ mod needs the
matching MSVC-ABI LLVM libc++/CRT configuration and qualified host bindings;
see [WINDOWS-ABI.md](WINDOWS-ABI.md). Use the C11 example or
[portable native input sample](../examples/cpp/native_input_action) as a
minimal optional-API starter.

## 3. Rust cdylib (hello_recaver)

```bash
cd examples/rust/hello_recaver
cargo build --release
```

Build for the desired host target using the corresponding system linker /
Android NDK, not the developer workstation's native architecture. For
Windows use the x86_64-pc-windows-msvc target. For Android use
aarch64-linux-android or armv7-linux-androideabi with the matching NDK
target linker. The sample resolves ProHook and the exact host target
dynamically and does not require Rust to reproduce internal C++ object
layouts. Runtime qualification is still required per host.

## 4. Pack and launch

Place the compiled modules below `libraries/<target>/` as described in
[PACKAGING.md](PACKAGING.md). Place the supplied `mod.toml` at package
root. For these multi-target samples no global native filename is set;
the host selects its architecture from the native subdirectories. Confirm
the selected library actually loaded; a package without a matching
binary is not successful native initialization.

Pure Lua mods use the packaged [sample script](../examples/lua/engine-info);
no native compiler is needed.
