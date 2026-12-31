#!/usr/bin/env bash
# Host lifecycle and full-call ABI regression with the real sample library.
set -euo pipefail
cd "$(dirname "$0")/.."
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
cc="${CC:-cc}"
"$cc" -std=c11 -fPIC -shared -Wall -Wextra -Werror -Iinclude \
    examples/c/prohook_c_mod/src/prohook_mod.c -ldl -Wl,--no-undefined \
    -o "$tmp/libprohook_c_mod.so"
"$cc" -std=c11 -Wall -Wextra -Werror -rdynamic tests/prohook_example_mock.c \
    -ldl -o "$tmp/mock"
"$tmp/mock" "$tmp/libprohook_c_mod.so"
if command -v rustc >/dev/null; then
    rustc --edition=2021 --crate-type=cdylib examples/rust/hello_recaver/src/lib.rs \
        -o "$tmp/libhello_recaver.so"
    "$tmp/mock" "$tmp/libhello_recaver.so"
else
    echo "SKIP: Rust toolchain not installed"
fi
