/*
 * File: 20261229_027_process_shared_sync.c
 *
 * Demonstrates:
 * 1. Shared memory using mmap()
 * 2. Process-shared mutex
 * 3. pthread_mutexattr_setpshared()
 * 4. Synchronization between parent and child processes
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define ITERATIONS 100000

typedef struct
{
    pthread_mutex_t mutex;
    int counter;
} SharedData;

int main(void)
{
    /* Allocate memory shared between processes */
    SharedData *shared = mmap(
        NULL,
        sizeof(SharedData),
        PROT_READ | PROT_WRITE,
        MAP_SHARED | MAP_ANONYMOUS,
        -1,
        0
    );

    if (shared == MAP_FAILED)
    {
        perror("mmap");
        return EXIT_FAILURE;
    }

    shared->counter = 0;

    pthread_mutexattr_t attr;

    int ret = pthread_mutexattr_init(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "mutexattr_init: %s\n", strerror(ret));
        munmap(shared, sizeof(SharedData));
        return EXIT_FAILURE;
    }

    /* Enable process-shared mutex behaviour */
    ret = pthread_mutexattr_setpshared(
        &attr,
        PTHREAD_PROCESS_SHARED
    );

    if (ret != 0)
    {
        fprintf(stderr, "setpshared: %s\n", strerror(ret));
        pthread_mutexattr_destroy(&attr);
        munmap(shared, sizeof(SharedData));
        return EXIT_FAILURE;
    }

    ret = pthread_mutex_init(&shared->mutex, &attr);

    pthread_mutexattr_destroy(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "mutex_init: %s\n", strerror(ret));
        munmap(shared, sizeof(SharedData));
        return EXIT_FAILURE;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork");
        pthread_mutex_destroy(&shared->mutex);
        munmap(shared, sizeof(SharedData));
        return EXIT_FAILURE;
    }

    if (pid == 0)
    {
        /* Child process */
        for (int i = 0; i < ITERATIONS; i++)
        {
            pthread_mutex_lock(&shared->mutex);
            shared->counter++;
            pthread_mutex_unlock(&shared->mutex);
        }

        printf("Child: Completed %d increments.\n", ITERATIONS);

        munmap(shared, sizeof(SharedData));
        _exit(EXIT_SUCCESS);
    }
    else
    {
        /* Parent process */
        for (int i = 0; i < ITERATIONS; i++)
        {
            pthread_mutex_lock(&shared->mutex);
            shared->counter++;
            pthread_mutex_unlock(&shared->mutex);
        }

        int status;

        if (waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid");
            pthread_mutex_destroy(&shared->mutex);
            munmap(shared, sizeof(SharedData));
            return EXIT_FAILURE;
        }

        if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS)
        {
            fprintf(stderr, "Child process failed.\n");
            pthread_mutex_destroy(&shared->mutex);
            munmap(shared, sizeof(SharedData));
            return EXIT_FAILURE;
        }

        printf("Parent: Completed %d increments.\n", ITERATIONS);

        printf("Final counter value: %d\n", shared->counter);
        printf("Expected counter value: %d\n", 2 * ITERATIONS);

        pthread_mutex_destroy(&shared->mutex);
        munmap(shared, sizeof(SharedData));
    }

    return EXIT_SUCCESS;
}

/*
gcc -std=c11 -Wall -Wextra -pthread \
20261229_027_process_shared_sync.c \
-o 027_process_shared_sync

./027_process_shared_sync

Output:


*/

