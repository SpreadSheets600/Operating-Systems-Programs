#!/bin/sh

if ! command -v cal >/dev/null 2>&1; then
    printf 'The cal command is required.\n' >&2
    exit 1
fi

exec cal "$@"
