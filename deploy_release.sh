#!/bin/zsh
set -euo pipefail

case "${1:-}" in
    debug)
        build_dir="cmake-build-debug"
        ;;
    release)
        build_dir="cmake-build-release"
        ;;
    *)
        echo "Usage: $0 debug|release" >&2
        exit 1
        ;;
esac

cmake --build "$build_dir" --target release