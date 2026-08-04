# plugin-api

## Releasing

`VERSION` holds the next release's version string (e.g. `0.15`). To cut a
release:

1. Bump `VERSION`.
2. Run `./deploy_release.sh <debug|release>`, where the argument selects
   which CMake build directory to build from (`cmake-build-debug` or
   `cmake-build-release`). That directory must already be configured
   (`cmake -S . -B <dir>`).

This builds the CMake `release` target, which commits all pending changes,
tags the commit with the version from `VERSION`, and pushes both the commit
and the tag to `origin`. There is no dry-run mode — running it performs the
commit/tag/push for real, so make sure `VERSION` is bumped and your changes
are ready to ship before running it.
