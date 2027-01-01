// POSIX pthread_once: One-time initialization

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4

pthread_once_t once_control = PTHREAD_ONCE_INIT;

int shared_resource = 0;

// Initialization routine
void initialize_resource(void)
{
    printf("\nInitializing shared resource...\n");

    shared_resource = 100;

    printf("Shared resource initialized.\n\n");
}

// Worker thread
void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    printf("Thread %d: Started.\n", thread_id);

    // Execute initialization routine only once
    int ret = pthread_once(&once_control, initialize_resource);

    if (ret != 0)
    {
        fprintf(stderr, "Thread %d: pthread_once: %s\n",
                thread_id, strerror(ret));
        return NULL;
    }

    printf("Thread %d: Using shared_resource = %d\n",
           thread_id, shared_resource);

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    int ret;
    int created = 0;

    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i + 1;

        ret = pthread_create(&threads[i], NULL,
                             worker, &thread_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_create: %s\n", strerror(ret));

            for (int j = 0; j < created; j++)
            {
                pthread_join(threads[j], NULL);
            }

            return 1;
        }

        created++;
    }

    for (int i = 0; i < created; i++)
    {
        ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return 1;
        }
    }

    printf("\nMain: All threads completed.\n");

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_016_once_control.c \
-o 016_once_control

./016_once_control

Output:

Thread 1: Started.

Initializing shared resource...
Shared resource initialized.

Thread 1: Using shared_resource = 100
Thread 4: Started.
Thread 4: Using shared_resource = 100
Thread 2: Started.
Thread 2: Using shared_resource = 100
Thread 3: Started.
Thread 3: Using shared_resource = 100

Main: All threads completed.

*/


