#!/bin/sh

uid=$(id -u) || exit 1
if [ "$uid" -eq 0 ]; then
    printf 'Running as root. Disk usage follows.\n'
    exec df -h
fi

printf 'Running as a non-root user.\n'
