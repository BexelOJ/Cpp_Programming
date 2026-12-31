/*
 * File: 20261229_026_robust_mutex.c
 *
 * Demonstrates:
 * 1. Robust mutex initialization
 * 2. Owner thread terminating while holding mutex
 * 3. EOWNERDEAD handling
 * 4. pthread_mutex_consistent()
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

pthread_mutex_t mutex;
int shared_data = 0;

void *worker(void *arg)
{
    (void)arg;

    printf("Worker: Acquiring mutex...\n");

    int ret = pthread_mutex_lock(&mutex);

    if (ret != 0)
    {
        fprintf(stderr, "Worker: mutex_lock failed: %s\n",
                strerror(ret));
        return NULL;
    }

    printf("Worker: Mutex acquired.\n");

    shared_data = 100;

    printf("Worker: Updating shared data to %d.\n", shared_data);

    printf("Worker: Exiting without unlocking mutex!\n");

    /* Simulate unexpected thread termination */
    pthread_exit(NULL);
}

int main(void)
{
    pthread_mutexattr_t attr;
    pthread_t thread;

    int ret = pthread_mutexattr_init(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "mutexattr_init failed: %s\n",
                strerror(ret));
        return EXIT_FAILURE;
    }

    ret = pthread_mutexattr_setrobust(&attr, PTHREAD_MUTEX_ROBUST);

    if (ret != 0)
    {
        fprintf(stderr, "setrobust failed: %s\n", strerror(ret));
        pthread_mutexattr_destroy(&attr);
        return EXIT_FAILURE;
    }

    ret = pthread_mutex_init(&mutex, &attr);

    pthread_mutexattr_destroy(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "mutex_init failed: %s\n", strerror(ret));
        return EXIT_FAILURE;
    }

    ret = pthread_create(&thread, NULL, worker, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create failed: %s\n",
                strerror(ret));
        pthread_mutex_destroy(&mutex);
        return EXIT_FAILURE;
    }

    ret = pthread_join(thread, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_join failed: %s\n",
                strerror(ret));
        pthread_mutex_destroy(&mutex);
        return EXIT_FAILURE;
    }

    printf("\nMain: Trying to acquire mutex...\n");

    ret = pthread_mutex_lock(&mutex);

    if (ret == EOWNERDEAD)
    {
        printf("Main: Previous owner terminated unexpectedly!\n");

        printf("Main: Shared data may be inconsistent.\n");
        printf("Main: Current shared_data = %d\n", shared_data);

        /*
         * Application must inspect and repair shared data here.
         * This example accepts the current value as consistent.
         */
        ret = pthread_mutex_consistent(&mutex);

        if (ret != 0)
        {
            fprintf(stderr, "mutex_consistent failed: %s\n",
                    strerror(ret));

            /*
             * Mutex remains locked by this thread.
             * Unlocking without making it consistent
             * leaves it permanently unrecoverable.
             */
            pthread_mutex_unlock(&mutex);
            pthread_mutex_destroy(&mutex);
            return EXIT_FAILURE;
        }

        printf("Main: Mutex marked consistent.\n");
    }
    else if (ret != 0)
    {
        fprintf(stderr, "mutex_lock failed: %s\n", strerror(ret));
        pthread_mutex_destroy(&mutex);
        return EXIT_FAILURE;
    }

    printf("Main: Accessing shared data = %d\n", shared_data);

    pthread_mutex_unlock(&mutex);

    pthread_mutex_destroy(&mutex);

    printf("Main: Program completed.\n");

    return EXIT_SUCCESS;
}

/*
gcc -std=c11 -Wall -Wextra -pthread \
20261229_026_robust_mutex.c \
-o 026_robust_mutex

./026_robust_mutex

Output:


*/

