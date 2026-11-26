#!/bin/bash

set -e
set -o pipefail
cd "$(dirname "$0")"

if [ ! -d node_modules ]; then
	npm install
fi

exec npx tsx src/java-load-all.ts "$@"
