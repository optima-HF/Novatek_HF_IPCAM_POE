#!/bin/bash
# Build source_release_v1.0 (host demos by default)
set -euo pipefail
cd "$(dirname "$0")"
make clean
make HOST=1 "$@"
make test
echo "Build OK. Artifacts in build/out/"
