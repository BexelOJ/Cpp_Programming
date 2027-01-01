// POSIX Semaphore: Thread synchronization

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>

sem_t semaphore;

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    printf("Thread %d: Waiting for semaphore...\n", thread_id);

    if (sem_wait(&semaphore) != 0)
    {
        perror("sem_wait");
        return NULL;
    }

    printf("Thread %d: Acquired semaphore.\n", thread_id);

    printf("Thread %d: Using shared resource...\n", thread_id);

    // Simulate some work
    for (volatile int i = 0; i < 100000000; i++)
    {
    }

    printf("Thread %d: Releasing semaphore.\n", thread_id);

    if (sem_post(&semaphore) != 0)
    {
        perror("sem_post");
        return NULL;
    }

    return NULL;
}

int main(void)
{
    pthread_t thread1, thread2;

    int id1 = 1;
    int id2 = 2;

    // Initialize semaphore:
    // pshared = 0 means shared between threads in this process.
    // Initial value = 1 means one thread can acquire it.
    if (sem_init(&semaphore, 0, 1) != 0)
    {
        perror("sem_init");
        return 1;
    }

    if (pthread_create(&thread1, NULL, worker, &id1) != 0)
    {
        perror("pthread_create thread1");
        sem_destroy(&semaphore);
        return 1;
    }

    if (pthread_create(&thread2, NULL, worker, &id2) != 0)
    {
        perror("pthread_create thread2");

        pthread_join(thread1, NULL);
        sem_destroy(&semaphore);
        return 1;
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    sem_destroy(&semaphore);

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_012_semaphore.c \
-o 012_semaphore

./012_semaphore

Output:

Thread 1: Waiting for semaphore...
Thread 1: Acquired semaphore.
Thread 2: Waiting for semaphore...
Thread 1: Using shared resource...
Thread 1: Releasing semaphore.
Thread 2: Acquired semaphore.
Thread 2: Using shared resource...
Thread 2: Releasing semaphore.

*/


