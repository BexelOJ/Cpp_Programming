// Configure thread attributes

// POSIX Thread Attributes

#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <errno.h>

void *worker_routine(void *arg)
{
    int thread_id = *(int *)arg;

    printf("Worker thread %d started\n", thread_id);

    printf("Worker thread %d executing...\n", thread_id);

    return NULL;
}

int main(void)
{
    pthread_t thread1;
    pthread_attr_t attr;

    int id1 = 1;
    int detach_state;
    size_t stack_size;

    // Initialize thread attributes
    int ret = pthread_attr_init(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_init: %s\n",
                strerror(ret));
        return 1;
    }

    // Configure detached state
    ret = pthread_attr_setdetachstate(
              &attr, PTHREAD_CREATE_JOINABLE);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_setdetachstate: %s\n",
                strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Configure stack size
    ret = pthread_attr_setstacksize(&attr, 1024 * 1024);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_setstacksize: %s\n",
                strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Read configured attributes
    pthread_attr_getdetachstate(&attr, &detach_state);
    pthread_attr_getstacksize(&attr, &stack_size);

    printf("Thread attributes configured:\n");

    printf("Detach state: %s\n",
           detach_state == PTHREAD_CREATE_JOINABLE
               ? "JOINABLE" : "DETACHED");

    printf("Stack size: %zu bytes\n", stack_size);

    // Create thread using configured attributes
    ret = pthread_create(&thread1, &attr,
                         worker_routine, &id1);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n",
                strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Destroy attribute object
    pthread_attr_destroy(&attr);

    // Wait for worker thread
    pthread_join(thread1, NULL);

    printf("Main thread: Worker completed\n");

    return 0;
}

/*
Compile:

gcc -Wall -Wextra -pthread \
20261229_004_thread_attributes.c -o 004_thread_attributes

Execute:
./004_thread_attributes

Output:

Thread attributes configured:
Detach state: JOINABLE
Stack size: 1048576 bytes
Worker thread 1 started
Worker thread 1 executing...
Main thread: Worker completed

*/


