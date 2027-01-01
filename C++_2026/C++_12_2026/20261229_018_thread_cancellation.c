// POSIX Thread Cancellation

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

void *worker(void *arg)
{
    (void)arg;

    int old_state;

    // Enable thread cancellation
    int ret = pthread_setcancelstate(PTHREAD_CANCEL_ENABLE,
                                     &old_state);

    if (ret != 0)
    {
        fprintf(stderr, "setcancelstate: %s\n", strerror(ret));
        return NULL;
    }

    // Use deferred cancellation
    ret = pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "setcanceltype: %s\n", strerror(ret));
        return NULL;
    }

    printf("Worker: Thread started.\n");

    while (1)
    {
        printf("Worker: Performing task...\n");

        // Cancellation point
        sleep(1);
    }

    return NULL;
}

int main(void)
{
    pthread_t worker_thread;

    int ret;

    // Create worker thread
    ret = pthread_create(&worker_thread, NULL, worker, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(ret));
        return 1;
    }

    // Allow worker to execute
    sleep(3);

    printf("\nMain: Requesting worker cancellation.\n");

    // Request cancellation
    ret = pthread_cancel(worker_thread);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_cancel: %s\n", strerror(ret));
        pthread_join(worker_thread, NULL);
        return 1;
    }

    // Wait for worker termination
    void *thread_result = NULL;

    ret = pthread_join(worker_thread, &thread_result);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_join: %s\n", strerror(ret));
        return 1;
    }

    if (thread_result == PTHREAD_CANCELED)
    {
        printf("Main: Worker thread was cancelled.\n");
    }

    printf("Main: Program completed.\n");

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_018_thread_cancellation.c \
-o 018_thread_cancellation

./018_thread_cancellation

Output:

Worker: Thread started.
Worker: Performing task...
Worker: Performing task...
Worker: Performing task...

Main: Requesting worker cancellation.
Main: Worker thread was cancelled.
Main: Program completed.

*/


