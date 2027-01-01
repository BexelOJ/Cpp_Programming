// POSIX Barrier: Thread synchronization

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 3

pthread_barrier_t barrier;

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    printf("Thread %d: Starting preparation...\n", thread_id);

    // Simulate different preparation times
    for (volatile int i = 0; i < thread_id * 50000000; i++)
    {
    }

    printf("Thread %d: Preparation completed. Waiting at barrier.\n",
           thread_id);

    int ret = pthread_barrier_wait(&barrier);

    if (ret == PTHREAD_BARRIER_SERIAL_THREAD)
    {
        printf("\nAll threads reached the barrier.\n");
        printf("Thread %d: Performing serial operation.\n", thread_id);
    }
    else if (ret != 0)
    {
        fprintf(stderr, "Thread %d: barrier_wait: %s\n",
                thread_id, strerror(ret));
        return NULL;
    }

    printf("Thread %d: Continuing execution.\n", thread_id);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    int ret;
    int created = 0;

    // Initialize barrier for 3 participating threads
    ret = pthread_barrier_init(&barrier, NULL, NUM_THREADS);

    if (ret != 0)
    {
        fprintf(stderr, "barrier_init: %s\n", strerror(ret));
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

    // Wait for all worker threads
    for (int i = 0; i < created; i++)
    {
        ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return 1;
        }
    }

    pthread_barrier_destroy(&barrier);

    return 0;

cleanup:
    /*
     * If fewer than NUM_THREADS were created, the barrier
     * cannot complete. This example exits the process after
     * the creation failure rather than joining blocked threads.
     */
    exit(EXIT_FAILURE);
}

/*
gcc -Wall -Wextra -pthread \
20261229_015_barrier.c \
-o 015_barrier

./015_barrier

Output:

Thread 1: Starting preparation...
Thread 3: Starting preparation...
Thread 2: Starting preparation...
Thread 1: Preparation completed. Waiting at barrier.
Thread 2: Preparation completed. Waiting at barrier.
Thread 3: Preparation completed. Waiting at barrier.

All threads reached the barrier.
Thread 3: Performing serial operation.
Thread 3: Continuing execution.
Thread 2: Continuing execution.
Thread 1: Continuing execution.

*/


