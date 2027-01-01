// Creation and joining of multiple threads

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int a = 0;

void* thread_function(void *arg)
{
    int thread_id = *(int *)arg;

    for (int i = 1; i <= 5; i++)
    {
        printf("Thread %d: Count = %d\n", thread_id, i);
        printf("    Value of a is %d\n", a++);
        sleep(1);
    }

    return NULL;
}

int main(void)
{
    pthread_t thread1, thread2;

    int id1 = 1;
    int id2 = 2;

    printf("Main thread started\n");

    pthread_create(&thread1, NULL, thread_function, &id1);

    pthread_create(&thread2, NULL, thread_function, &id2);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Both threads completed\n");

    return 0;
}

/*
gcc -Wall -Wextra -pthread 20261229_001_first_thread.c -o 001_first_thread

./001_first_thread


Output:

Main thread started
Thread 1: Count = 1
Thread 2: Count = 1
Thread 1: Count = 2
Thread 2: Count = 2
Thread 1: Count = 3
Thread 2: Count = 3
Thread 1: Count = 4
Thread 2: Count = 4
Thread 1: Count = 5
Thread 2: Count = 5
Both threads completed

*/




