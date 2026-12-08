# Experiment 11 — File and Directory Menu

Lab date **23-11-2026** · Submission **30-11-2026**

Run the script with a Linux shell from this folder.

## Check and create files and directories

Use a menu to test paths with `-f` and `-d`, create an empty regular file, or create a directory. File creation uses shell noclobber mode to preserve existing file contents.

Source file [`file-directory-menu.sh`](file-directory-menu.sh).

```sh
#!/bin/sh

while true; do
    printf '\n%s\n' '1. Check file' '2. Check directory' \
        '3. Create file' '4. Create directory' '5. Exit'
    printf 'Choice: '
    IFS= read -r choice || exit 0

    case "$choice" in
        5) exit 0 ;;
        1|2|3|4) ;;
        *) printf 'Invalid choice.\n'; continue ;;
    esac

    printf 'Path: '
    IFS= read -r path || exit 0
    if [ -z "$path" ]; then
        printf 'Enter a path.\n'
        continue
    fi

    case "$choice" in
        1)
            if [ -f "$path" ]; then
                printf 'Regular file exists: %s\n' "$path"
            else
                printf 'No regular file at: %s\n' "$path"
            fi
            ;;
        2)
            if [ -d "$path" ]; then
                printf 'Directory exists: %s\n' "$path"
            else
                printf 'No directory at: %s\n' "$path"
            fi
            ;;
        3)
            if [ -e "$path" ] || [ -L "$path" ]; then
                printf 'Path already exists: %s\n' "$path"
            elif (set -C; : > "$path"); then
                printf 'Created file: %s\n' "$path"
            fi
            ;;
        4)
            if mkdir -- "$path"; then
                printf 'Created directory: %s\n' "$path"
            fi
            ;;
    esac
done
```

### Run

```sh
sh file-directory-menu.sh
```

### Result

In a fresh directory, choose 3 with `lab notes.txt` and 4 with `practice`. Choose 1 and 2 with the same respective paths to confirm both exist, then choose 5 to exit.
