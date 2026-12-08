#!/usr/bin/env bash

if [[ $# -ne 1 || ! $1 =~ ^[0-9]{1,4}$ ]] || (( 10#$1 == 0 )); then
    printf 'Usage: bash leap-year.sh YEAR (1–9999)\n' >&2
    exit 2
fi

year=$((10#$1))
if (( year % 400 == 0 || (year % 4 == 0 && year % 100 != 0) )); then
    printf '%d is a leap year.\n' "$year"
else
    printf '%d is not a leap year.\n' "$year"
fi
