#include <errno.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int failed = 0;

    for (int round = 0; round < 3; round++) {
        if (fork() == -1) {
            perror("fork");
            failed = 1;
            break;
        }
    }

    if (!failed)
        puts("Hello World");

    // Every process reaps the children it created.
    for (;;) {
        int status;
        if (wait(&status) > 0) {
            if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
                failed = 1;
        } else if (errno == ECHILD) {
            return failed;
        } else if (errno != EINTR) {
            perror("wait");
            return 1;
        }
    }
}
