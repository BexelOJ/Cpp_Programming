/*
 * File: 20261229_024_atomic_operations.c
 *
 * Demonstrates:
 * 1. C11 atomic variables
 * 2. atomic_fetch_add()
 * 3. Thread-safe shared counter
 */

#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>

#define NUM_THREADS 4
#define INCREMENTS 100000

atomic_int counter = 0;

void *increment_counter(void *arg)
{
    int thread_id = *(int *)arg;

    for (int i = 0; i < INCREMENTS; i++)
    {
        atomic_fetch_add(&counter, 1);
    }

    printf("Thread %d completed\n", thread_id);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;

        int ret = pthread_create(
            &threads[i],
            NULL,
            increment_counter,
            &thread_ids[i]
        );

        if (ret != 0)
        {
            fprintf(stderr, "pthread_create failed: %d\n", ret);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        int ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join failed: %d\n", ret);
            exit(EXIT_FAILURE);
        }
    }

    printf("\nExpected counter value: %d\n",
           NUM_THREADS * INCREMENTS);

    printf("Actual counter value:   %d\n",
           atomic_load(&counter));

    return 0;
}

/*
gcc -std=c11 -Wall -Wextra -pthread \
20261229_024_atomic_operations.c \
-o 024_atomic_operations

./024_atomic_operations

Output:


*/

