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
