# Experiments 12–14 — Pipes, Disk Usage, and Listing Backups

Lab date **07-12-2026** · Submission **07-12-2026**

Run the commands from this folder on Linux. The C exercise requires GCC, and the scripts use the standard Linux command-line utilities.

## Experiment 12 — Read and write through a pipe

Create an unnamed pipe with `pipe()`. The child writes a short message and closes its write end. The parent closes its own write end, reads until EOF, and waits for the child.

Source file [`PipeReadWrite.c`](PipeReadWrite.c).

```c
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int ends[2];
    if (pipe(ends) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t child = fork();
    if (child == -1) {
        perror("fork");
        close(ends[0]);
        close(ends[1]);
        return 1;
    }

    if (child == 0) {
        const char message[] = "Hello through the pipe!\n";
        close(ends[0]);
        ssize_t written = write(ends[1], message, sizeof message - 1);
        close(ends[1]);
        if (written != (ssize_t)(sizeof message - 1)) {
            if (written < 0)
                perror("write");
            else
                fputs("Incomplete pipe write\n", stderr);
            return 1;
        }
        return 0;
    }

    close(ends[1]);
    char buffer[64];
    ssize_t count;
    int failed = 0;
    while ((count = read(ends[0], buffer, sizeof buffer)) > 0) {
        if (fwrite(buffer, 1, (size_t)count, stdout) != (size_t)count) {
            perror("fwrite");
            failed = 1;
            break;
        }
    }
    if (count < 0) {
        perror("read");
        failed = 1;
    }
    close(ends[0]);

    int status;
    if (waitpid(child, &status, 0) == -1) {
        perror("waitpid");
        return 1;
    }
    return failed || !WIFEXITED(status) || WEXITSTATUS(status) != 0;
}
```

### Run

```sh
gcc -Wall -Wextra PipeReadWrite.c -o pipe-read-write
./pipe-read-write
```

### Result

The parent prints `Hello through the pipe!`.

## Experiment 13 — Check for root and display disk usage

Check the effective user ID with `id -u`. For ID 0, use `df -h` to show usage and available space for mounted filesystems.

Source file [`check-root-disk.sh`](check-root-disk.sh).

```sh
#!/bin/sh

uid=$(id -u) || exit 1
if [ "$uid" -eq 0 ]; then
    printf 'Running as root. Disk usage follows.\n'
    exec df -h
fi

printf 'Running as a non-root user.\n'
```

### Run

```sh
sh check-root-disk.sh
sudo sh check-root-disk.sh
```

### Result

The script identifies the effective user as root or non-root. The root run also prints the disk usage table.

## Experiment 14 — Back up long-listing output

Save the output of `ls -l` with the system date, time, and time zone. The optional argument selects the directory to list and defaults to the current directory. Each backup has a unique name and is saved in the working directory.

Source file [`backup-listing.sh`](backup-listing.sh).

```sh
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
```

### Run

```sh
sh backup-listing.sh .
```

### Result

The script prints the path of a `listing-*.txt` file containing the timestamp and the directory listing.
