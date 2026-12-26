# plugin-api

This includes all the common interfaces for Qt Plugins for DataTransformPro application. None of the deliverables here are directly usable or useful.

## Versioning

There are two independent version numbers:

| Version              | Where                            | What it means                                                                                  |
|----------------------|----------------------------------|------------------------------------------------------------------------------------------------|
| `DTP_PLUGIN_VERSION` | `CMakeLists.txt`                 | Plugin interface version, appended to every `Q_DECLARE_INTERFACE` IID (e.g. `org.epistatic.PluginInterface/0.9.0`). |
| `VERSION`            | `VERSION` file in the repo root  | This repo's release, used as the git tag (e.g. `0.26`).                                        |

Every release bumps `VERSION`. Only releases that change the interface also bump
`DTP_PLUGIN_VERSION`.

## Incrementing `DTP_PLUGIN_VERSION`

Bump it whenever the interface shape changes: a virtual method is added, removed,
reordered or re-signatured in any `*PluginInterface.h`, or a field is added, removed,
reordered or retyped in a model struct carried across the plugin boundary (e.g.
`FileReport`, `ColumnReport`). The new IID makes an old plugin fail `qobject_cast`
cleanly against a new host, instead of loading with a vtable or layout mismatch.

1. Edit the value in `CMakeLists.txt`:

   ```cmake
   set(DTP_PLUGIN_VERSION "0.10.0" CACHE INTERNAL "plugin interface version")
   ```

   This is the only place it is set. `src/dtp/Version.h` builds every IID from it via
   `DTP_PLUGIN_INTERFACE(...)`, so do not hard-code a version in any `Q_DECLARE_INTERFACE`.
2. If a model struct's layout changed, also bump its `static constexpr quint16 version`
   (e.g. `FileReport::version`, `ColumnReport::version`).
3. Rebuild so CMake reconfigures and the header checks compile against the new value:

   ```sh
   cmake --build <build-dir> -- -j4
   ```

4. Release as below. Then update the host (DataTransferPro) and every plugin to the new
   plugin-api tag and rebuild them all; any plugin not rebuilt will no longer load.

## Releasing

`VERSION` holds the next release's version string (e.g. `0.27`). To cut a release:

1. If the interface changed, bump `DTP_PLUGIN_VERSION` first (see above).
2. Bump `VERSION`.
3. Run `./deploy_release.sh <debug|release>`, where the argument selects which CMake
   build directory to build from (`cmake-build-debug` or `cmake-build-release`). That
   directory must already be configured (`cmake -S . -B <dir>`).

This builds the CMake `release` target (`cmake/Release.cmake`), which stages **all**
pending changes (`git add -A`), commits them as `Release <VERSION>`, tags the commit with
the version from `VERSION`, and pushes both the commit and the tag to `origin`. There is
no dry-run mode — running it performs the commit/tag/push for real, so make sure
`git status` shows only what you intend to ship before running it. Releasing a `VERSION`
that is already tagged fails at the tag step, after the local commit has been made and
before anything is pushed.
