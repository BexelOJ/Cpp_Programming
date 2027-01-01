/*
 * File: 20261229_009_mutex.c
 * Topic: POSIX Mutex
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 5
#define INCREMENT_COUNT 1000000

// Shared global variable
int counter = 0;

// Mutex declaration
pthread_mutex_t lock;

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    for (int i = 0; i < INCREMENT_COUNT; i++)
    {
        // Acquire mutex
        int ret = pthread_mutex_lock(&lock);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_mutex_lock: %s\n",
                    strerror(ret));
            return NULL;
        }

        // Critical section
        counter++;

        // Release mutex
        ret = pthread_mutex_unlock(&lock);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_mutex_unlock: %s\n",
                    strerror(ret));
            return NULL;
        }
    }

    printf("Thread %d completed\n", thread_id);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize mutex
    int ret = pthread_mutex_init(&lock, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_mutex_init: %s\n",
                strerror(ret));
        return 1;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;

        ret = pthread_create(
            &threads[i],
            NULL,
            worker,
            &thread_ids[i]
        );

        if (ret != 0)
        {
            fprintf(stderr, "pthread_create: %s\n",
                    strerror(ret));

            // Wait for previously created threads
            for (int j = 0; j < i; j++)
            {
                pthread_join(threads[j], NULL);
            }

            pthread_mutex_destroy(&lock);
            return 1;
        }
    }

    // Join all threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n",
                    strerror(ret));

            // Do not destroy a mutex while workers may use it
            return 1;
        }
    }

    printf("\nExpected counter value: %d\n",
           NUM_THREADS * INCREMENT_COUNT);

    printf("Actual counter value:   %d\n", counter);

    // Destroy mutex
    ret = pthread_mutex_destroy(&lock);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_mutex_destroy: %s\n",
                strerror(ret));
        return 1;
    }

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_009_mutex.c \
-o 009_mutex

./009_mutex

Output:

Thread 3 completed
Thread 1 completed
Thread 2 completed
Thread 4 completed
Thread 5 completed

Expected counter value: 5000000
Actual counter value:   5000000

*/


