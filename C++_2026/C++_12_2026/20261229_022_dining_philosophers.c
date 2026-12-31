// Dining Philosophers Problem
// POSIX Threads and Mutexes
// Deadlock prevention using resource ordering

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5
#define NUM_MEALS 3

pthread_mutex_t forks[NUM_PHILOSOPHERS];

void *philosopher(void *arg)
{
    int id = *(int *)arg;

    // Each philosopher needs two adjacent forks
    int left_fork = id;
    int right_fork = (id + 1) % NUM_PHILOSOPHERS;

    // Enforce a global resource acquisition order
    int first_fork = left_fork < right_fork
                     ? left_fork : right_fork;

    int second_fork = left_fork < right_fork
                      ? right_fork : left_fork;

    for (int meal = 1; meal <= NUM_MEALS; meal++)
    {
        printf("Philosopher %d: Thinking...\n", id);

        sleep(1);

        // Acquire first fork
        int ret = pthread_mutex_lock(&forks[first_fork]);

        if (ret != 0)
        {
            fprintf(stderr, "Fork lock: %s\n", strerror(ret));
            return NULL;
        }

        printf("Philosopher %d: Picked up fork %d\n",
               id, first_fork);

        // Acquire second fork
        ret = pthread_mutex_lock(&forks[second_fork]);

        if (ret != 0)
        {
            fprintf(stderr, "Fork lock: %s\n", strerror(ret));
            pthread_mutex_unlock(&forks[first_fork]);
            return NULL;
        }

        printf("Philosopher %d: Picked up fork %d\n",
               id, second_fork);

        // Eating
        printf("Philosopher %d: Eating meal %d...\n",
               id, meal);

        sleep(1);

        // Release forks
        pthread_mutex_unlock(&forks[second_fork]);
        pthread_mutex_unlock(&forks[first_fork]);

        printf("Philosopher %d: Finished meal %d.\n",
               id, meal);
    }

    printf("Philosopher %d: Finished all meals.\n", id);

    return NULL;
}

int main(void)
{
    pthread_t philosophers[NUM_PHILOSOPHERS];
    int philosopher_ids[NUM_PHILOSOPHERS];

    int ret;
    int initialized = 0;
    int created = 0;

    // Initialize all forks
    for (int i = 0; i < NUM_PHILOSOPHERS; i++)
    {
        ret = pthread_mutex_init(&forks[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "Mutex initialization: %s\n",
                    strerror(ret));

            for (int j = 0; j < initialized; j++)
                pthread_mutex_destroy(&forks[j]);

            return 1;
        }

        initialized++;
    }

    // Create philosopher threads
    for (int i = 0; i < NUM_PHILOSOPHERS; i++)
    {
        philosopher_ids[i] = i;

        ret = pthread_create(&philosophers[i], NULL,
                             philosopher, &philosopher_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "Thread creation: %s\n", strerror(ret));
            goto cleanup;
        }

        created++;
    }

    // Wait for all philosophers
    for (int i = 0; i < created; i++)
    {
        ret = pthread_join(philosophers[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "Thread join: %s\n", strerror(ret));
            return 1;
        }
    }

    printf("\nMain: All philosophers finished eating.\n");

    // Destroy fork mutexes
    for (int i = 0; i < initialized; i++)
        pthread_mutex_destroy(&forks[i]);

    return 0;

cleanup:
    /*
     * The global fork ordering prevents deadlock.
     * Existing threads can finish before we destroy mutexes.
     */
    for (int i = 0; i < created; i++)
        pthread_join(philosophers[i], NULL);

    for (int i = 0; i < initialized; i++)
        pthread_mutex_destroy(&forks[i]);

    return 1;
}

/*
gcc -Wall -Wextra -pthread \
20261229_022_dining_philosophers.c \
-o 022_dining_philosophers

./022_dining_philosophers

Output:


*/

