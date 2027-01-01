/*
 * File: 20261229_010_recursive_mutex.c
 * Topic: POSIX Recursive Mutex
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

pthread_mutex_t lock;

void function_c(void)
{
    pthread_mutex_lock(&lock);

    printf("Inside function_c()\n");

    pthread_mutex_unlock(&lock);
}

void function_b(void)
{
    pthread_mutex_lock(&lock);

    printf("Inside function_b()\n");

    function_c();

    pthread_mutex_unlock(&lock);
}

void function_a(void)
{
    pthread_mutex_lock(&lock);

    printf("Inside function_a()\n");

    function_b();

    pthread_mutex_unlock(&lock);
}

void *worker(void *arg)
{
    (void)arg;

    function_a();

    return NULL;
}

int main(void)
{
    pthread_t thread;
    pthread_mutexattr_t attr;

    int ret;

    // Initialize mutex attributes
    ret = pthread_mutexattr_init(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_mutexattr_init: %s\n",
                strerror(ret));
        return 1;
    }

    // Configure recursive mutex type
    ret = pthread_mutexattr_settype(
        &attr,
        PTHREAD_MUTEX_RECURSIVE
    );

    if (ret != 0)
    {
        fprintf(stderr, "pthread_mutexattr_settype: %s\n",
                strerror(ret));

        pthread_mutexattr_destroy(&attr);
        return 1;
    }

    // Initialize recursive mutex
    ret = pthread_mutex_init(&lock, &attr);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_mutex_init: %s\n",
                strerror(ret));

        pthread_mutexattr_destroy(&attr);
        return 1;
    }

    // Destroy attribute object
    pthread_mutexattr_destroy(&attr);

    // Create worker thread
    ret = pthread_create(&thread, NULL, worker, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(ret));

        pthread_mutex_destroy(&lock);
        return 1;
    }

    // Wait for worker
    ret = pthread_join(thread, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_join: %s\n", strerror(ret));

        // Do not destroy the mutex if thread completion is uncertain.
        return 1;
    }

    // Destroy mutex
    ret = pthread_mutex_destroy(&lock);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_mutex_destroy: %s\n",
                strerror(ret));
        return 1;
    }

    printf("Main: Recursive mutex destroyed\n");

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_010_recursive_mutex.c \
-o 010_recursive_mutex

./010_recursive_mutex

Output:

Inside function_a()
Inside function_b()
Inside function_c()
Main: Recursive mutex destroyed

*/


