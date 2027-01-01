/*
 * File: 20261229_006_thread_scheduling.c
 * Topic: POSIX Thread Scheduling
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sched.h>

void *worker(void *arg)
{
    int thread_id = *(int *)arg;

    int policy;
    struct sched_param param;

    // Get scheduling policy
    int ret = pthread_getschedparam(
        pthread_self(),
        &policy,
        &param
    );

    if (ret != 0)
    {
        fprintf(stderr, "pthread_getschedparam: %s\n",
                strerror(ret));
        return NULL;
    }

    printf("\nWorker Thread ID: %d\n", thread_id);

    switch (policy)
    {
        case SCHED_OTHER:
            printf("Scheduling Policy: SCHED_OTHER\n");
            break;

        case SCHED_FIFO:
            printf("Scheduling Policy: SCHED_FIFO\n");
            break;

        case SCHED_RR:
            printf("Scheduling Policy: SCHED_RR\n");
            break;

        default:
            printf("Scheduling Policy: Unknown\n");
            break;
    }

    printf("Scheduling Priority: %d\n", param.sched_priority);

    return NULL;
}

int main(void)
{
    pthread_t thread;
    pthread_attr_t attr;

    int thread_id = 1;
    int ret;
    int policy;

    struct sched_param param;

    // Initialize thread attributes
    ret = pthread_attr_init(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_init: %s\n", strerror(ret));
        return 1;
    }

    // Set scheduling policy
    ret = pthread_attr_setschedpolicy(&attr, SCHED_OTHER);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_setschedpolicy: %s\n",
                strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Set scheduling priority
    param.sched_priority = 0;

    ret = pthread_attr_setschedparam(&attr, &param);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_setschedparam: %s\n",
                strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Use explicitly configured scheduling attributes
    ret = pthread_attr_setinheritsched(
        &attr,
        PTHREAD_EXPLICIT_SCHED
    );

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_setinheritsched: %s\n",
                strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Create thread
    ret = pthread_create(
        &thread,
        &attr,
        worker,
        &thread_id
    );

    if (ret != 0)
    {
        fprintf(stderr, "pthread_create: %s\n", strerror(ret));
        pthread_attr_destroy(&attr);
        return 1;
    }

    // Destroy attribute object
    ret = pthread_attr_destroy(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_destroy: %s\n",
                strerror(ret));
        pthread_join(thread, NULL);
        return 1;
    }

    // Wait for worker
    ret = pthread_join(thread, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_join: %s\n", strerror(ret));
        return 1;
    }

    return 0;
}


/*
gcc -Wall -Wextra -pthread \
20261229_006_thread_scheduling.c \
-o 006_thread_scheduling

./006_thread_scheduling

Output:

Worker Thread ID: 1
Scheduling Policy: SCHED_OTHER
Scheduling Priority: 0

*/


