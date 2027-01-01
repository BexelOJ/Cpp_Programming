// Producer-Consumer Problem
// Synchronization using Mutex and Condition Variables

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define TOTAL_ITEMS 10

int buffer[BUFFER_SIZE];

int in = 0;
int out = 0;
int count = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

// Producer thread
void *producer(void *arg)
{
    (void)arg;

    for (int item = 1; item <= TOTAL_ITEMS; item++)
    {
        pthread_mutex_lock(&lock);

        // Wait if buffer is full
        while (count == BUFFER_SIZE)
        {
            printf("Producer: Buffer full. Waiting...\n");
            pthread_cond_wait(&not_full, &lock);
        }

        // Produce item
        buffer[in] = item;

        printf("Producer: Produced item %d at position %d\n",
               item, in);

        in = (in + 1) % BUFFER_SIZE;
        count++;

        // Notify consumer
        pthread_cond_signal(&not_empty);

        pthread_mutex_unlock(&lock);

        sleep(1);
    }

    return NULL;
}

// Consumer thread
void *consumer(void *arg)
{
    (void)arg;

    for (int i = 0; i < TOTAL_ITEMS; i++)
    {
        pthread_mutex_lock(&lock);

        // Wait if buffer is empty
        while (count == 0)
        {
            printf("Consumer: Buffer empty. Waiting...\n");
            pthread_cond_wait(&not_empty, &lock);
        }

        // Consume item
        int item = buffer[out];

        printf("Consumer: Consumed item %d from position %d\n",
               item, out);

        out = (out + 1) % BUFFER_SIZE;
        count--;

        // Notify producer
        pthread_cond_signal(&not_full);

        pthread_mutex_unlock(&lock);

        sleep(2);
    }

    return NULL;
}

int main(void)
{
    pthread_t producer_thread;
    pthread_t consumer_thread;

    int ret;

    // Create producer
    ret = pthread_create(&producer_thread, NULL, producer, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "Producer creation: %s\n", strerror(ret));
        return 1;
    }

    // Create consumer
    ret = pthread_create(&consumer_thread, NULL, consumer, NULL);

    if (ret != 0)
    {
        fprintf(stderr, "Consumer creation: %s\n", strerror(ret));

        // Wake and stop the producer safely
        pthread_mutex_lock(&lock);
        pthread_cond_broadcast(&not_full);
        pthread_mutex_unlock(&lock);

        pthread_cancel(producer_thread);
        pthread_join(producer_thread, NULL);

        return 1;
    }

    // Wait for both threads
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_mutex_destroy(&lock);

    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    printf("\nMain: Producer-Consumer operation completed.\n");

    return 0;
}

/*
gcc -Wall -Wextra -pthread \
20261229_020_producer_consumer.c \
-o 020_producer_consumer

./020_producer_consumer

Output:

Producer: Produced item 1 at position 0
Consumer: Consumed item 1 from position 0
Producer: Produced item 2 at position 1
Consumer: Consumed item 2 from position 1
Producer: Produced item 3 at position 2
Producer: Produced item 4 at position 3
Consumer: Consumed item 3 from position 2
Producer: Produced item 5 at position 4
Producer: Produced item 6 at position 0
Consumer: Consumed item 4 from position 3
Producer: Produced item 7 at position 1
Producer: Produced item 8 at position 2
Consumer: Consumed item 5 from position 4
Producer: Produced item 9 at position 3
Producer: Produced item 10 at position 4
Consumer: Consumed item 6 from position 0
Consumer: Consumed item 7 from position 1
Consumer: Consumed item 8 from position 2
Consumer: Consumed item 9 from position 3
Consumer: Consumed item 10 from position 4

Main: Producer-Consumer operation completed.

*/


