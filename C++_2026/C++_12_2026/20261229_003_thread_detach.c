/*
 * File: 20261229_003_thread_detach.c
 * Topic: POSIX Thread Detachment
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

void *thread_function(void *arg)
{
    int id = *(int *)arg;

    for (int i = 1; i <= 5; i++)
    {
        printf("Detached Thread %d: Count = %d\n", id, i);

        sleep(1);
    }

    printf("Detached Thread %d completed\n", id);

    return NULL;
}

int main(void)
{
    pthread_t thread1;
    int id1 = 1;

    printf("Main thread started\n");

    int result = pthread_create(
        &thread1,
        NULL,
        thread_function,
        &id1
    );

    if (result != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(result));
        return 1;
    }

    result = pthread_detach(thread1);

    if (result != 0)
    {
        fprintf(stderr, "pthread_detach: %s\n", strerror(result));
        pthread_join(thread1, NULL);
        return 1;
    }

    printf("Thread detached successfully\n");

    for (int i = 1; i <= 3; i++)
    {
        printf("Main Thread: Count = %d\n", i);
        sleep(1);
    }

    printf("Main thread completed\n");

    return 0;
}



/*
gcc -Wall -Wextra -pthread 20261229_003_thread_detach.c -o 003_thread_detach

./003_thread_detach

Output:

Main thread started
Thread detached successfully
Main Thread: Count = 1
Detached Thread 1: Count = 1
Main Thread: Count = 2
Detached Thread 1: Count = 2
Main Thread: Count = 3
Detached Thread 1: Count = 3
Main thread completed

*/



