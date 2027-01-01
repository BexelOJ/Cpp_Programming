// POSIX Signals with Threads

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

pthread_t worker_thread;

void signal_handler(int signal_number)
{
    printf("\nWorker: Received signal %d\n", signal_number);
}

void *worker(void *arg)
{
    (void)arg;

    printf("Worker: Thread started. TID = %lu\n",
           (unsigned long)pthread_self());

    while (1)
    {
        printf("Worker: Performing task...\n");
        sleep(1);
    }

    return NULL;
}

int main(void)
{
    struct sigaction sa;

    // Configure signal handler
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGUSR1, &sa, NULL) != 0)
    {
        perror("sigaction");
        return 1;
    }

    // Create worker thread
    int ret = pthread_create(&worker_thread, NULL, worker, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(ret));
        return 1;
    }

    sleep(3);

    printf("\nMain: Sending SIGUSR1 to worker thread.\n");

    // Send signal specifically to worker thread
    ret = pthread_kill(worker_thread, SIGUSR1);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_kill: %s\n", strerror(ret));
        pthread_cancel(worker_thread);
        pthread_join(worker_thread, NULL);
        return 1;
    }

    sleep(2);

    printf("\nMain: Cancelling worker thread.\n");

    pthread_cancel(worker_thread);
    pthread_join(worker_thread, NULL);

    printf("Main: Program completed.\n");

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_019_thread_signals.c \
-o 019_thread_signals

./019_thread_signals

Output:

Worker: Thread started. TID = 138969178175168
Worker: Performing task...
Worker: Performing task...
Worker: Performing task...

Main: Sending SIGUSR1 to worker thread.

Worker: Received signal 10
Worker: Performing task...
Worker: Performing task...

Main: Cancelling worker thread.
Worker: Performing task...
Main: Program completed.

*/


