// POSIX Read-Write Lock

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

pthread_rwlock_t rwlock;

int shared_data = 100;

void *reader(void *arg)
{
    int reader_id = *(int *)arg;

    // Acquire read lock
    int ret = pthread_rwlock_rdlock(&rwlock);

    if (ret != 0)
    {
        fprintf(stderr, "Reader %d: rdlock: %s\n",
                reader_id, strerror(ret));
        return NULL;
    }

    printf("Reader %d: Reading shared_data = %d\n",
           reader_id, shared_data);

    // Simulate reading
    for (volatile int i = 0; i < 100000000; i++)
    {
    }

    printf("Reader %d: Finished reading.\n", reader_id);

    pthread_rwlock_unlock(&rwlock);

    return NULL;
}

void *writer(void *arg)
{
    (void)arg;

    // Acquire write lock
    int ret = pthread_rwlock_wrlock(&rwlock);

    if (ret != 0)
    {
        fprintf(stderr, "Writer: wrlock: %s\n", strerror(ret));
        return NULL;
    }

    printf("Writer: Acquired write lock.\n");

    shared_data = 200;

    printf("Writer: Updated shared_data = %d\n", shared_data);

    // Simulate writing
    for (volatile int i = 0; i < 100000000; i++)
    {
    }

    printf("Writer: Finished writing.\n");

    pthread_rwlock_unlock(&rwlock);

    return NULL;
}

int main(void)
{
    pthread_t readers[3];
    pthread_t writer_thread;

    int reader_ids[3] = {1, 2, 3};
    int ret;

    ret = pthread_rwlock_init(&rwlock, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "rwlock_init: %s\n", strerror(ret));
        return 1;
    }

    // Create reader threads
    int readers_created = 0;

    for (int i = 0; i < 3; i++)
    {
        ret = pthread_create(&readers[i], NULL,
                             reader, &reader_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "Reader creation: %s\n", strerror(ret));
            goto cleanup;
        }

        readers_created++;
    }

    // Create writer thread
    ret = pthread_create(&writer_thread, NULL, writer, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "Writer creation: %s\n", strerror(ret));
        goto cleanup;
    }

    // Wait for writer
    ret = pthread_join(writer_thread, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "Writer join: %s\n", strerror(ret));
        return 1;
    }

    // Wait for readers
    for (int i = 0; i < readers_created; i++)
    {
        ret = pthread_join(readers[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "Reader join: %s\n", strerror(ret));
            return 1;
        }
    }

    pthread_rwlock_destroy(&rwlock);

    return 0;

cleanup:
    for (int i = 0; i < readers_created; i++)
    {
        pthread_join(readers[i], NULL);
    }

    pthread_rwlock_destroy(&rwlock);

    return 1;
}

/*
gcc -Wall -Wextra -pthread \
20261229_013_read_write_lock.c \
-o 013_read_write_lock

./013_read_write_lock

Output:

Reader 1: Reading shared_data = 100
Reader 2: Reading shared_data = 100
Reader 3: Reading shared_data = 100
Reader 1: Finished reading.
Reader 2: Finished reading.
Reader 3: Finished reading.
Writer: Acquired write lock.
Writer: Updated shared_data = 200
Writer: Finished writing.

*/


