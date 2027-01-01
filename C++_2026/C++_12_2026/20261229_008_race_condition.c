/*
 * File: 20261229_008_race_condition.c
 * Topic: Race Condition in POSIX Threads
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 5
#define INCREMENT_COUNT 1000000

// Shared global variable
int counter = 0;

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    for (int i = 0; i < INCREMENT_COUNT; i++)
    {
        // No mutex protection
        counter++;
    }

    printf("Thread %d completed\n", thread_id);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;

        int ret = pthread_create(
            &threads[i],
            NULL,
            worker,
            &thread_ids[i]
        );

        if (ret != 0)
        {
            fprintf(stderr, "pthread_create: %s\n", strerror(ret));

            for (int j = 0; j < i; j++)
            {
                pthread_join(threads[j], NULL);
            }

            return 1;
        }
    }

    // Wait for all threads
    for (int i = 0; i < NUM_THREADS; i++)
    {
        int ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return 1;
        }
    }

    printf("\nExpected counter value: %d\n",
           NUM_THREADS * INCREMENT_COUNT);

    printf("Actual counter value:   %d\n", counter);

    return 0;
}


/*
gcc -Wall -Wextra -pthread \
20261229_008_race_condition.c \
-o 008_race_condition

./008_race_condition

Output:

Thread 2 completed
Thread 1 completed
Thread 5 completed
Thread 3 completed
Thread 4 completed

Expected counter value: 5000000
Actual counter value:   3558489

*/


