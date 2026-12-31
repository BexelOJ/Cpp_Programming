#include <stdio.h>
#include <pthread.h>

int result = 0;
int completed = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *worker(void *arg)
{
    pthread_mutex_lock(&lock);

    result = 100;
    completed = 1;

    pthread_cond_signal(&cond);

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void)
{
    pthread_t thread;

    pthread_create(&thread, NULL, worker, NULL);
    pthread_detach(thread);

    pthread_mutex_lock(&lock);

    while (!completed)
    {
        pthread_cond_wait(&cond, &lock);
    }

    printf("Worker result: %d\n", result);

    pthread_mutex_unlock(&lock);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}


/*
gcc -Wall -Wextra -pthread 20261230_001_detached_communication.c -o 001_detached_communication
./detached_communication

Output:


*/

