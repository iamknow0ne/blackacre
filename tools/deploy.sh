#!/bin/bash
# Puts a packed web build online: ./tools/deploy.sh <folder with the build>   (gh-pages branch)
set -e; R="$(cd "$(dirname "$0")/.." && pwd)"; W="$(cd "${1:-$R/web}" && pwd)"; [ -f "$W/index.html" ] || { echo "no build in $W"; exit 1; }
cd "$R"; T=$(mktemp -d); I="$T/index"
python3 "$R/.github/arcade/prepare.py" "$W"
export GIT_INDEX_FILE="$I"; git --work-tree="$W" add -A -f .; TREE=$(git write-tree)
git fetch -q origin gh-pages 2>/dev/null && P="-p $(git rev-parse FETCH_HEAD)" || P=""
C=$(git commit-tree "$TREE" $P -m "Play page: ${2:-update}"); git push origin "$C:refs/heads/gh-pages"; echo "deployed $C"
