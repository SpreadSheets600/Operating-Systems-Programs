#!/bin/sh

if [ "$#" -ne 1 ] || [ -z "$1" ]; then
    printf 'Usage: sh check-user.sh USERNAME\n' >&2
    exit 2
fi

if entry=$(getent -- passwd "$1"); then
    # getent also accepts numeric UIDs, so compare the returned login name.
    if [ "${entry%%:*}" = "$1" ]; then
        printf 'User %s exists.\n' "$1"
        exit 0
    fi
else
    status=$?
    if [ "$status" -ne 2 ]; then
        printf 'Account lookup failed.\n' >&2
        exit 2
    fi
fi

printf 'User %s does not exist.\n' "$1"
exit 1
