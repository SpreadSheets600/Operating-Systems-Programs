#!/bin/sh

if [ "$#" -gt 1 ]; then
    printf 'Usage: sh backup-listing.sh [DIRECTORY]\n' >&2
    exit 2
fi

directory=${1-.}
if [ ! -d "$directory" ]; then
    printf 'Directory not found: %s\n' "$directory" >&2
    exit 1
fi

timestamp=$(date '+%Y-%m-%d_%H-%M-%S%z') || exit 1
listing=$(ls -l -- "$directory") || exit 1
backup=$(mktemp "./listing-${timestamp}-XXXXXX.txt") || exit 1
if ! printf 'System date and time: %s\nDirectory: %s\n\n%s\n' \
    "$timestamp" "$directory" "$listing" > "$backup"; then
    rm -f -- "$backup"
    exit 1
fi

printf 'Saved listing to %s\n' "$backup"
