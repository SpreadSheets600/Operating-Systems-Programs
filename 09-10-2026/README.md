# Experiments 9 and 10 — Threads and Shell Utilities

Lab date **09-10-2026** · Submission **23-11-2026**

Run the commands from this folder. The thread examples require GCC and POSIX threads. The shell exercises use Linux account lookup with `getent`, Bash for the leap-year check, and a `cal` implementation for the calendar.

## Experiment 9a — Create a thread

The original [thread creation exercise](../14-09-2026/README.md#program-3-threads) uses `pthread_create()` and `pthread_join()`. The worker prints 1 through 10, then the main thread prints 20 through 30.

```sh
gcc -Wall -Wextra -pthread ../14-09-2026/Threads.c -o threads
./threads
```

## Experiment 9b — Demonstrate a race condition

Demonstrate a lost update. Both threads load the same counter value before either stores its increment. The barrier makes that order reproducible, and the atomic loads and stores keep the individual accesses well-defined.

Source file [`RaceCondition.c`](RaceCondition.c).

```c
#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

static atomic_int counter;
static pthread_barrier_t reads_finished;

static void *increment(void *arg)
{
    (void)arg;
    int value = atomic_load(&counter);

    // Both threads read the old value before either stores its update.
    pthread_barrier_wait(&reads_finished);
    atomic_store(&counter, value + 1);
    return NULL;
}

int main(void)
{
    pthread_t threads[2];
    int error = pthread_barrier_init(&reads_finished, NULL, 2);
    if (error != 0) {
        fprintf(stderr, "pthread_barrier_init: %s\n", strerror(error));
        return 1;
    }

    for (int i = 0; i < 2; i++) {
        error = pthread_create(&threads[i], NULL, increment, NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            return 1;
        }
    }

    for (int i = 0; i < 2; i++) {
        error = pthread_join(threads[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));
            return 1;
        }
    }

    pthread_barrier_destroy(&reads_finished);
    printf("Expected counter: 2\nActual counter: %d\n", atomic_load(&counter));
    return 0;
}
```

### Run

```sh
gcc -std=c11 -Wall -Wextra -pthread RaceCondition.c -o race-condition
./race-condition
```

### Result

The program prints an expected counter of `2` and an actual counter of `1`. A single atomic read-modify-write such as `atomic_fetch_add()` would preserve both increments.

## Experiment 10a — Display a calendar

Display the current month with no arguments, or pass a month and year.

Source file [`display-calendar.sh`](display-calendar.sh).

```sh
#!/bin/sh

if ! command -v cal >/dev/null 2>&1; then
    printf 'The cal command is required.\n' >&2
    exit 1
fi

exec cal "$@"
```

### Run

```sh
sh display-calendar.sh
sh display-calendar.sh 10 2026
```

### Result

The second command displays the October 2026 calendar.

## Experiment 10b — Check for a leap year

Check the Gregorian leap-year rule. Years divisible by 400 are leap years. Other years must be divisible by 4 and have a nonzero remainder when divided by 100.

Source file [`leap-year.sh`](leap-year.sh).

```sh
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
```

### Run

```sh
bash leap-year.sh 2000
bash leap-year.sh 1900
bash leap-year.sh 2028
```

### Result

The script classifies 2000 and 2028 as leap years and 1900 as a common year.

## Experiment 10c — Check whether a user exists

Look up a login name using the system account database.

Source file [`check-user.sh`](check-user.sh).

```sh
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
```

### Run

```sh
sh check-user.sh root
sh check-user.sh oslab-no-such-user
```

### Result

The script reports whether each login exists. It returns status 0 for an existing login, 1 for a missing login, and 2 for invalid usage or a lookup error.
