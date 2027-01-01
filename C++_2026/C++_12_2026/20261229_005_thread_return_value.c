/*
 * File: 20261229_005_thread_return_value.c
 * Topic: Returning values from POSIX threads
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

void *worker(void *arg)
{
    int number = *(int *)arg;

    int *result = malloc(sizeof(int));

    if (result == NULL)
    {
        return NULL;
    }

    *result = number * number;

    printf("Worker: Calculated square = %d\n", *result);

    return result;
}

int main(void)
{
    pthread_t thread;

    int number = 10;
    void *thread_result = NULL;

    // Create thread
    int ret = pthread_create(&thread, NULL, worker, &number);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(ret));
        return 1;
    }

    // Wait for thread and collect its return value
    ret = pthread_join(thread, &thread_result);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_join: %s\n", strerror(ret));
        return 1;
    }

    if (thread_result != NULL)
    {
        printf("Main: Received result = %d\n",
               *(int *)thread_result);

        free(thread_result);
    }
    else
    {
        printf("Worker failed to allocate memory\n");
    }

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_005_thread_return_value.c \
-o 005_thread_return_value

./005_thread_return_value

Output:

Worker: Calculated square = 100
Main: Received result = 100

*/


