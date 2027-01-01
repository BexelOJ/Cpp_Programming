// POSIX Spinlock: Thread synchronization

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

pthread_spinlock_t spinlock;

int shared_counter = 0;

#define NUM_THREADS 3
#define ITERATIONS 100000

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        int ret = pthread_spin_lock(&spinlock);

        if (ret != 0)
        {
            fprintf(stderr, "Thread %d: spin_lock: %s\n",
                    thread_id, strerror(ret));
            return NULL;
        }

        // Critical section
        shared_counter++;

        pthread_spin_unlock(&spinlock);
    }

    printf("Thread %d: Completed.\n", thread_id);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    int ret;
    int created = 0;

    // Initialize spinlock
    ret = pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    if (ret != 0)
    {
        fprintf(stderr, "spin_init: %s\n", strerror(ret));
        return 1;
    }

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;

        ret = pthread_create(&threads[i], NULL,
                             worker, &thread_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_create: %s\n", strerror(ret));
            goto cleanup;
        }

        created++;
    }

    // Join worker threads
    for (int i = 0; i < created; i++)
    {
        ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return 1;
        }
    }

    printf("\nExpected counter: %d\n",
           NUM_THREADS * ITERATIONS);

    printf("Actual counter:   %d\n", shared_counter);

    pthread_spin_destroy(&spinlock);

    return 0;

cleanup:
    for (int i = 0; i < created; i++)
    {
        pthread_join(threads[i], NULL);
    }

    pthread_spin_destroy(&spinlock);

    return 1;
}

/*
gcc -Wall -Wextra -pthread \
20261229_014_spinlock.c \
-o 014_spinlock

./014_spinlock

Output:

Thread 2: Completed.
Thread 1: Completed.
Thread 3: Completed.

Expected counter: 300000
Actual counter:   300000

*/


