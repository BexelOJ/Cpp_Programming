/*
 * File: 20261229_007_shared_data.c
 * Topic: Shared Data between POSIX Threads
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 3
#define INCREMENT_COUNT 100000

// Shared global variable
int counter = 0;

// Mutex to protect shared data
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    for (int i = 0; i < INCREMENT_COUNT; i++)
    {
        // Lock mutex before accessing shared data
        int ret = pthread_mutex_lock(&lock);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_mutex_lock: %s\n",
                    strerror(ret));
            return NULL;
        }

        counter++;

        // Unlock mutex after modifying shared data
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

    // Create multiple threads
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
            fprintf(stderr, "pthread_create: %s\n",
                    strerror(ret));

            // Wait for threads already created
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
            fprintf(stderr, "pthread_join: %s\n",
                    strerror(ret));
            return 1;
        }
    }

    printf("\nFinal counter value: %d\n", counter);

    pthread_mutex_destroy(&lock);

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_007_shared_data.c \
-o 007_shared_data

./007_shared_data

Output:

Thread 3 completed
Thread 1 completed
Thread 2 completed

Final counter value: 300000

*/


