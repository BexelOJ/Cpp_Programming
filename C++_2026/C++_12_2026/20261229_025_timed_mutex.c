/*
 * File: 20261229_025_timed_mutex.c
 *
 * Demonstrates:
 * 1. pthread_mutex_timedlock()
 * 2. Timed mutex acquisition
 * 3. ETIMEDOUT handling
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg)
{
    (void)arg;

    printf("Worker: Trying to acquire mutex...\n");

    struct timespec deadline;

    if (clock_gettime(CLOCK_REALTIME, &deadline) != 0)
    {
        perror("clock_gettime");
        return NULL;
    }

    /* Wait for a maximum of 3 seconds */
    deadline.tv_sec += 3;

    int ret = pthread_mutex_timedlock(&mutex, &deadline);

    if (ret == 0)
    {
        printf("Worker: Mutex acquired successfully!\n");

        printf("Worker: Accessing shared resource...\n");

        pthread_mutex_unlock(&mutex);
    }
    else if (ret == ETIMEDOUT)
    {
        printf("Worker: Timeout! Could not acquire mutex.\n");
    }
    else
    {
        fprintf(stderr, "Worker: timedlock failed: %s\n",
                strerror(ret));
    }

    return NULL;
}

int main(void)
{
    pthread_t thread;

    printf("Main: Acquiring mutex...\n");

    int ret = pthread_mutex_lock(&mutex);

    if (ret != 0)
    {
        fprintf(stderr, "Main: mutex_lock failed: %s\n",
                strerror(ret));
        return EXIT_FAILURE;
    }

    printf("Main: Mutex acquired. Starting worker.\n");

    ret = pthread_create(&thread, NULL, worker, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create failed: %s\n",
                strerror(ret));

        pthread_mutex_unlock(&mutex);
        return EXIT_FAILURE;
    }

    /* Hold mutex longer than worker's timeout */
    sleep(5);

    printf("Main: Releasing mutex.\n");

    ret = pthread_mutex_unlock(&mutex);

    if (ret != 0)
    {
        fprintf(stderr, "mutex_unlock failed: %s\n",
                strerror(ret));
        return EXIT_FAILURE;
    }

    ret = pthread_join(thread, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_join failed: %s\n",
                strerror(ret));
        return EXIT_FAILURE;
    }

    pthread_mutex_destroy(&mutex);

    printf("Main: Program completed.\n");

    return EXIT_SUCCESS;
}

/*
gcc -std=c11 -Wall -Wextra -pthread \
20261229_025_timed_mutex.c \
-o 025_timed_mutex

./025_timed_mutex

Output:


*/

