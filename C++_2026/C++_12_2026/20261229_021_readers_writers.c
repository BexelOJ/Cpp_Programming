// Readers-Writers Problem
// Synchronization using Mutex and Condition Variables

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_READERS 3
#define NUM_WRITERS 2

int shared_data = 100;

int active_readers = 0;
int active_writers = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

pthread_cond_t readers_ok = PTHREAD_COND_INITIALIZER;
pthread_cond_t writers_ok = PTHREAD_COND_INITIALIZER;

// Reader thread
void *reader(void *arg)
{
    int reader_id = *(int *)arg;

    pthread_mutex_lock(&lock);

    // Wait while a writer is active
    while (active_writers > 0)
    {
        pthread_cond_wait(&readers_ok, &lock);
    }

    active_readers++;

    printf("Reader %d: Started reading. Active readers = %d\n",
           reader_id, active_readers);

    pthread_mutex_unlock(&lock);

    // Read shared data
    printf("Reader %d: shared_data = %d\n",
           reader_id, shared_data);

    sleep(2);

    pthread_mutex_lock(&lock);

    active_readers--;

    printf("Reader %d: Finished reading. Active readers = %d\n",
           reader_id, active_readers);

    // If this was the last reader, wake a waiting writer
    if (active_readers == 0)
    {
        pthread_cond_signal(&writers_ok);
    }

    pthread_mutex_unlock(&lock);

    return NULL;
}

// Writer thread
void *writer(void *arg)
{
    int writer_id = *(int *)arg;

    pthread_mutex_lock(&lock);

    // Wait while readers or another writer are active
    while (active_readers > 0 || active_writers > 0)
    {
        pthread_cond_wait(&writers_ok, &lock);
    }

    active_writers = 1;

    printf("Writer %d: Acquired write access.\n", writer_id);

    pthread_mutex_unlock(&lock);

    // Write shared data
    shared_data += 10;

    printf("Writer %d: Updated shared_data = %d\n",
           writer_id, shared_data);

    sleep(2);

    pthread_mutex_lock(&lock);

    active_writers = 0;

    printf("Writer %d: Finished writing.\n", writer_id);

    // Wake waiting readers
    pthread_cond_broadcast(&readers_ok);

    // Wake another waiting writer
    pthread_cond_signal(&writers_ok);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void)
{
    pthread_t readers[NUM_READERS];
    pthread_t writers[NUM_WRITERS];

    int reader_ids[NUM_READERS];
    int writer_ids[NUM_WRITERS];

    int readers_created = 0;
    int writers_created = 0;
    int ret;

    // Create reader threads
    for (int i = 0; i < NUM_READERS; i++)
    {
        reader_ids[i] = i + 1;

        ret = pthread_create(&readers[i], NULL,
                             reader, &reader_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "Reader creation: %s\n", strerror(ret));
            goto cleanup;
        }

        readers_created++;
    }

    // Create writer threads
    for (int i = 0; i < NUM_WRITERS; i++)
    {
        writer_ids[i] = i + 1;

        ret = pthread_create(&writers[i], NULL,
                             writer, &writer_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "Writer creation: %s\n", strerror(ret));
            goto cleanup;
        }

        writers_created++;
    }

    // Join readers
    for (int i = 0; i < readers_created; i++)
    {
        ret = pthread_join(readers[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "Reader join: %s\n", strerror(ret));
            return 1;
        }
    }

    // Join writers
    for (int i = 0; i < writers_created; i++)
    {
        ret = pthread_join(writers[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "Writer join: %s\n", strerror(ret));
            return 1;
        }
    }

    printf("\nFinal shared_data = %d\n", shared_data);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&readers_ok);
    pthread_cond_destroy(&writers_ok);

    return 0;

cleanup:
    /*
     * Wake all workers so they can finish before joining.
     * This is a simplified creation-failure cleanup.
     */
    pthread_mutex_lock(&lock);
    pthread_cond_broadcast(&readers_ok);
    pthread_cond_broadcast(&writers_ok);
    pthread_mutex_unlock(&lock);

    /*
     * In a production implementation, use a shutdown flag
     * in the wait predicates to ensure blocked workers exit.
     */
    for (int i = 0; i < readers_created; i++)
        pthread_join(readers[i], NULL);

    for (int i = 0; i < writers_created; i++)
        pthread_join(writers[i], NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&readers_ok);
    pthread_cond_destroy(&writers_ok);

    return 1;
}

/*
gcc -Wall -Wextra -pthread \
20261229_021_readers_writers.c \
-o 021_readers_writers

./021_readers_writers

Output:


*/

