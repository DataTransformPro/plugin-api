# CLAUDE.md

Guidance for Claude Code when working in this repo.

This repo creates interfaces and common data models shared by DataTransferPro repository (desktop UI application) and
pluin-repository repoistory, which contains Qt plugin source.

DataTransferPro will load plugins on startup.

## Philosophy

- Predictable behaviour over clever optimizations
- clear C++20 over template metaprogramming;
small incremental changes over rewrites
- stable APIs (this repo is consumed by other repos, so interface changes break plugins and hosts)
- cross-platform (OSX/Windows 10+/Linux) design, though
- macOS is the only active dev platform, but code must compile on Linux and Windows 10 or later

## AI Working Rules

- Read this file before changing code.
- Prefer modifying existing code over new abstractions; keep patches minimal.
- Preserve existing architecture/naming; don't rewrite or reformat unrelated code.
- No new dependencies unless explicitly requested.
- Ask before architectural changes.
- Search for existing implementations before adding classes/helpers — never assume an API exists.

## Coding Conventions

RAII; no raw new/delete; `std::filesystem` over Qt APIs where Qt isn't required; const
correctness; early returns; keep functions focused; avoid unnecessary virtual interfaces;
`std::` prefix on all std types.

Namespace — all code in `src/dtp/` lives in `namespace api`:
- Open `namespace api {` after the includes, close with `}  // namespace api`; includes stay outside.
- Sub-namespaces nest (e.g. `api::model`) if ever needed; don't add them without asking.
- `Q_DECLARE_INTERFACE` must stay at global scope, after the closing brace, with the qualified
  name: `Q_DECLARE_INTERFACE(api::PluginInterface, "org.epistatic.PluginInterface/XX")`. Where `XX` is version number
  Consumers likewise use `Q_INTERFACES(api::WidgetPluginInterface)`.
- Forward declarations of these types must be inside `namespace api`, not at global scope.
- `using namespace api;` only in `.cpp` files, never in headers.
- Moving a type between namespaces is a source-breaking change for the host and all plugins.

Special members — for every class added/modified, verify copy/move ctors and assignment are
correct, not just declared:
- Move ctor param must be `T&&`, not `const T&&` (the latter is a rare, distinct overload).
- `= default` can be silently deleted if a base/member blocks it, with no error unless
  `-Wdefaulted-function-deleted` is on. Check `std::is_move_constructible_v<T>` /
  `std::is_copy_constructible_v<T>` when movability matters.
- Decide all four consistently (e.g. delete all four for non-copyable/non-movable types) rather
  than mixing defaulted/deleted without a documented reason.
- Interfaces with virtual methods need a virtual destructor.

## Null Pointer / Error Checks

- Flag `v.erase(pos)` on a `std::vector` that may be empty; suggest range-erase instead.
- After `static_cast`/`dynamic_cast`/`qobject_cast`, check for null.

## Plugin Interface Notes

Plugins are `QObject`s declaring interfaces via `Q_DECLARE_INTERFACE` + `Q_INTERFACES(...)`.
- `qobject_cast<T*>` only succeeds if the class listed `T` in `Q_INTERFACES` — it doesn't walk
  C++ inheritance, so a plugin must list every ancestor interface, and the host must probe each
  interface type explicitly (no enumeration API).
- `Q_PLUGIN_METADATA(... FILE "x.json")` is compiled into the binary at build time; a copy of the
  json next to the built plugin does nothing at runtime. Metadata is read back via
  `metaData.value("MetaData").toObject().value("YourKey")`, not the top level.
- A new interface must be added to the host's handle variant
  (`std::variant<PluginInterface*, WidgetPluginInterface*, KernelDensityPluginInterface*>`); an
  unmatched `iid` fails to load rather than falling back to the base interface.
- Interface changes are ABI/API changes for every plugin and host — keep them additive and ask first.

## Build

CMake + Qt6 + C++20. Adding/renaming source files → update the target's list in `CMakeLists.txt`.

```sh
cmake --build <build-dir> --target <target> -- -j4
```

## Testing Expectations

- Run existing tests when modifying/adding code; don't fix failing tests without asking.
- Don't mark work complete unless relevant tests compile.
- Catch2: run a single case with a plain positional arg (`./Tests "case name"`) or tag
  (`"[Tag]"`). `-c`/`--section` selects sections within already-matched cases — passing a case
  name to `-c` silently runs the whole suite.
- Tests that save/load files may need a `temp/` dir in the cwd; a missing dir can surface as
  size-mismatch assertions rather than a file-not-found error.
