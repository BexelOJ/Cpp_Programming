// POSIX Thread Local Storage (TLS)

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 3

pthread_key_t tls_key;

// Destructor called when a thread exits
void destroy_tls_data(void *data)
{
    free(data);
}

// Worker thread
void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    // Allocate thread-specific memory
    int *local_data = malloc(sizeof(int));

    if (local_data == NULL)
    {
        perror("malloc");
        return NULL;
    }

    *local_data = thread_id * 100;

    // Associate data with this thread
    int ret = pthread_setspecific(tls_key, local_data);

    if (ret != 0)
    {
        fprintf(stderr, "Thread %d: setspecific: %s\n",
                thread_id, strerror(ret));
        free(local_data);
        return NULL;
    }

    // Retrieve this thread's own data
    int *retrieved_data = pthread_getspecific(tls_key);

    if (retrieved_data != NULL)
    {
        printf("Thread %d: TLS data address = %p\n",
               thread_id, (void *)retrieved_data);

        printf("Thread %d: TLS value = %d\n",
               thread_id, *retrieved_data);

        (*retrieved_data)++;

        printf("Thread %d: Updated TLS value = %d\n",
               thread_id, *retrieved_data);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    int ret;
    int created = 0;

    // Create TLS key and register destructor
    ret = pthread_key_create(&tls_key, destroy_tls_data);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_key_create: %s\n", strerror(ret));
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

    // Wait for all threads
    for (int i = 0; i < created; i++)
    {
        ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return 1;
        }
    }

    // Delete TLS key after all threads have completed
    pthread_key_delete(tls_key);

    return 0;

cleanup:
    for (int i = 0; i < created; i++)
    {
        pthread_join(threads[i], NULL);
    }

    pthread_key_delete(tls_key);

    return 1;
}

/*
gcc -Wall -Wextra -pthread \
20261229_017_thread_local_storage.c \
-o 017_thread_local_storage

./017_thread_local_storage

Output:

Thread 1: TLS data address = 0x7fd644000880
Thread 1: TLS value = 100
Thread 1: Updated TLS value = 101
Thread 2: TLS data address = 0x7fd644000880
Thread 2: TLS value = 200
Thread 2: Updated TLS value = 201
Thread 3: TLS data address = 0x7fd644000880
Thread 3: TLS value = 300
Thread 3: Updated TLS value = 301

*/


