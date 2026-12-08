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
