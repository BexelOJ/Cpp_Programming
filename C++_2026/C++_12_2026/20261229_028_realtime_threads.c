/*
 * File: 20261229_028_realtime_threads.c
 *
 * Demonstrates:
 * 1. POSIX real-time scheduling
 * 2. SCHED_FIFO scheduling policy
 * 3. Thread priority configuration
 * 4. Explicit scheduling inheritance
 * 5. pthread_getschedparam()
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>
#include <string.h>
#include <errno.h>

#define NUM_THREADS 2

void *realtime_worker(void *arg)
{
    int thread_id = *(int *)arg;

    int policy;
    struct sched_param param;

    int ret = pthread_getschedparam(
        pthread_self(),
        &policy,
        &param
    );

    if (ret != 0)
    {
        fprintf(stderr, "Thread %d: %s\n",
                thread_id, strerror(ret));
        return NULL;
    }

    const char *policy_name = "UNKNOWN";

    if (policy == SCHED_FIFO)
        policy_name = "SCHED_FIFO";
    else if (policy == SCHED_RR)
        policy_name = "SCHED_RR";
    else if (policy == SCHED_OTHER)
        policy_name = "SCHED_OTHER";

    printf("Thread %d running\n", thread_id);
    printf("Scheduling policy: %s\n", policy_name);
    printf("Thread priority: %d\n", param.sched_priority);

    for (int i = 1; i <= 5; i++)
    {
        printf("Thread %d: Processing iteration %d\n",
               thread_id, i);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    pthread_attr_t attr;
    int thread_ids[NUM_THREADS];

    int ret = pthread_attr_init(&attr);

    if (ret != 0)
    {
        fprintf(stderr, "pthread_attr_init: %s\n", strerror(ret));
        return EXIT_FAILURE;
    }

    /* Select explicit scheduling rather than inheriting main's policy */
    ret = pthread_attr_setinheritsched(
        &attr,
        PTHREAD_EXPLICIT_SCHED
    );

    if (ret != 0)
    {
        fprintf(stderr, "setinheritsched: %s\n", strerror(ret));
        pthread_attr_destroy(&attr);
        return EXIT_FAILURE;
    }

    /* Configure SCHED_FIFO */
    ret = pthread_attr_setschedpolicy(&attr, SCHED_FIFO);

    if (ret != 0)
    {
        fprintf(stderr, "setschedpolicy: %s\n", strerror(ret));
        pthread_attr_destroy(&attr);
        return EXIT_FAILURE;
    }

    int min_priority = sched_get_priority_min(SCHED_FIFO);
    int max_priority = sched_get_priority_max(SCHED_FIFO);

    if (min_priority == -1 || max_priority == -1)
    {
        perror("sched_get_priority");
        pthread_attr_destroy(&attr);
        return EXIT_FAILURE;
    }

    printf("SCHED_FIFO priority range: %d - %d\n",
           min_priority, max_priority);

    for (int i = 0; i < NUM_THREADS; i++)
    {
        struct sched_param param;

        /*
         * Assign different priorities.
         * Higher numerical value means higher priority.
         */
        param.sched_priority = min_priority + i;

        ret = pthread_attr_setschedparam(&attr, &param);

        if (ret != 0)
        {
            fprintf(stderr, "setschedparam: %s\n", strerror(ret));
            pthread_attr_destroy(&attr);
            return EXIT_FAILURE;
        }

        thread_ids[i] = i + 1;

        ret = pthread_create(
            &threads[i],
            &attr,
            realtime_worker,
            &thread_ids[i]
        );

        if (ret != 0)
        {
            fprintf(stderr,
                    "pthread_create for thread %d: %s\n",
                    i + 1, strerror(ret));

            pthread_attr_destroy(&attr);

            for (int j = 0; j < i; j++)
                pthread_join(threads[j], NULL);

            return EXIT_FAILURE;
        }
    }

    pthread_attr_destroy(&attr);

    for (int i = 0; i < NUM_THREADS; i++)
    {
        ret = pthread_join(threads[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return EXIT_FAILURE;
        }
    }

    printf("\nMain: All real-time threads completed.\n");

    return EXIT_SUCCESS;
}

/*
gcc -std=c11 -Wall -Wextra -pthread \
20261229_028_realtime_threads.c \
-o 028_realtime_threads

./028_realtime_threads

Output:


*/

