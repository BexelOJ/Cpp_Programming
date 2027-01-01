// Condition Variable: Thread synchronization

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

int data_ready = 0;
int shared_data = 0;

void *producer(void *arg)
{
    (void)arg;

    pthread_mutex_lock(&lock);

    printf("Producer: Preparing data...\n");

    shared_data = 100;
    data_ready = 1;

    printf("Producer: Data is ready. Signalling consumer.\n");

    pthread_cond_signal(&condition);

    pthread_mutex_unlock(&lock);

    return NULL;
}

void *consumer(void *arg)
{
    (void)arg;

    pthread_mutex_lock(&lock);

    printf("Consumer: Waiting for data...\n");

    while (data_ready == 0)
    {
        pthread_cond_wait(&condition, &lock);
    }

    printf("Consumer: Received data = %d\n", shared_data);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void)
{
    pthread_t producer_thread;
    pthread_t consumer_thread;

    int ret;

    ret = pthread_create(&consumer_thread, NULL, consumer, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "Consumer thread: %s\n", strerror(ret));
        return 1;
    }

    ret = pthread_create(&producer_thread, NULL, producer, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "Producer thread: %s\n", strerror(ret));

        pthread_join(consumer_thread, NULL);
        return 1;
    }

    ret = pthread_join(producer_thread, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "Producer join: %s\n", strerror(ret));
        return 1;
    }

    ret = pthread_join(consumer_thread, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "Consumer join: %s\n", strerror(ret));
        return 1;
    }

    pthread_cond_destroy(&condition);
    pthread_mutex_destroy(&lock);

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_011_condition_variable.c \
-o 011_condition_variable

./011_condition_variable

Output:

Consumer: Waiting for data...
Producer: Preparing data...
Producer: Data is ready. Signalling consumer.
Consumer: Received data = 100

*/


