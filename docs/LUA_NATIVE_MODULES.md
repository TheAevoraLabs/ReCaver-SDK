# Native Lua modules (ReCaver 1.5 candidate)

Mods using the isolated `scripts/` environment can import a small explicit
allowlist of engine-built modules without shipping a native binary for each
platform. This works with both Lua 5.1 and LuaJIT.

## ZIP v1

```lua
local available, zip = pcall(require, "recaver.zip")
if not available then
    -- Older engine / stock Caver: keep your existing fallback.
    return
end
assert(zip.api_version == 1)

-- Treat strings as bytes; embedded NUL is supported.
local archive, err = zip.pack({
    ["settings.txt"] = "difficulty=normal",
    ["data/example.bin"] = "ABC\0DEF"
})
assert(archive, err)
for _, entry in ipairs(assert(zip.list(archive))) do
    print(entry.name, entry.size, entry.directory)
end
assert(zip.read(archive, "data/example.bin") == "ABC\0DEF")
```

| API | On success | On archive/limit error |
| --- | --- | --- |
| `zip.list(bytes)` | Ordered array of `{name, size, directory}`; validates entry headers, not every payload CRC | `nil, error` |
| `zip.read(bytes, name)` | Extracted file bytes with CRC verification | `nil, error` |
| `zip.pack({[name]=bytes, ...})` | ZIP bytes; regular files only, deterministic names/order/no current timestamps | `nil, error` |

Wrong top-level Lua argument types raise normal Lua argument errors. Names
must be relative ZIP paths using forward slashes. Encryption, symlinks,
special files, duplicate names and compression methods other than Store and
Deflate are rejected. Extraction returns bytes and does not write a file,
evaluate content or mount archives. The caller remains responsible for
interpreting and persisting data using existing APIs.

Limits per call: 32 MiB archive size, 8 MiB per uncompressed entry,
32 MiB total advertised expanded size, 1024 entries, 1024 bytes per entry
name, 64 MiB maximum miniz working allocator (excluding Lua strings and the
bounded C++ entry-name index). Intended for modest mod data interchange,
not for extracting entire game APKs.

## Require semantics

Ordinary local `require("file")`, `require("folder/file")`, and explicit
`.lua` imports still resolve under the mod script directory. The result is
cached for that environment, with nil converted to true. Failed imports
are not cached. Circular imports report a diagnostic rather than recurring
without limit. Script imports larger than 16 MiB or with lexical traversal,
absolute path, embedded NUL or drive prefixes are rejected. This is lexical
path validation, not a filesystem-level symlink sandbox.

The native name `recaver.zip` is reserved and exact-match only. Each mod
environment receives its own module table and require cache; mutation does
not alter another mod's imported table. The allowlist is engine code, not
user-controlled registration. This does **not** install LuaRocks, enable
`package.loadlib`, load arbitrary native DLLs/SOs, change AEGIS capabilities,
or replace the established native plugin lifecycle. Existing engine APIs,
including their own file/policy semantics, are unaffected; this should not
be construed as a hostile-code sandbox.

Qualification: run `bash tests/lua_modules/run.sh` on a Linux development
machine with GCC/Clang, make and Python 3. The runner builds the vendored
interpreters and tests actual module code, independent environment caches,
relative script behavior, cycle/error handling, valid ZIP interoperability,
archive limits, malformed names/headers and CRC failure.
