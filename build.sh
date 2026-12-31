#!/bin/sh

cd "$(dirname "$0")" || exit 1

if [ ! -f build.bin ]; then
    if ! command -v cc >/dev/null; then
        echo "error: cc is not on PATH." >&2
        exit 1
    fi
    cc -std=c11 -nostdinc -g -ffunction-sections -DBUILD_DEBUG -Isrc build.c -Wl,--gc-sections -o build.bin || exit 1
fi

./build.bin "$@"
