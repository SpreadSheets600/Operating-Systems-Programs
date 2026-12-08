# Process Creation Using fork() in CentOS 7

**Experiments 3–5** · Lab date **21-08-2026** · Submission **28-08-2026**

## Program 1: Print "Hello World"

To write a C program that prints `Hello World` on the terminal.

```c
#include <stdio.h>

int main() {
    printf("Hello World\n");
    return 0;
}
```

### Output

```text
Hello World
```

## Program 2 — Print Hello World eight times using fork()

Each process calls `fork()` in three rounds. The process count doubles each round, so eight processes print one line each. Each parent waits for its own children before exiting.

Source file [`HelloWorldFork.c`](HelloWorldFork.c).

```c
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
```

### Run

```sh
gcc -Wall -Wextra HelloWorldFork.c -o hello-fork
./hello-fork
```

### Result

The program prints `Hello World` on eight lines.

## Program 3: Display PID and PPID of Parent and Child

To write a C program using `fork()` and `<sys/types.h>` that creates a child process and displays the PID and PPID of both the parent and the child processes.

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) {
        printf("Child process : PID = %d, PPID = %d\n", getpid(), getppid());
    } else {
        printf("Parent process: PID = %d, PPID = %d\n", getpid(), getppid());
    }

    return 0;
}
```

### Output

```text
Parent process: PID = 3421, PPID = 2890
Child process : PID = 3422, PPID = 3421
```

## Program 4: Parent and Child Behavior with sleep()

To write a C program using `fork()` and `<sys/types.h>` that adds `sleep()` in the child process and observe the parent and child process behavior during execution.

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) {
        sleep(2);
        printf("Child process : PID = %d, PPID = %d\n", getpid(), getppid());
    } else {
        printf("Parent process: PID = %d, PPID = %d\n", getpid(), getppid());
    }

    return 0;
}
```

### Output

```text
Parent process: PID = 3510, PPID = 2890
Child process : PID = 3511, PPID = 1
```

## Result

C programs using `fork()` were written and executed successfully. The PID and PPID of parent and child processes were displayed, and the effect of `sleep()` on parent–child behavior was observed.
