/*
 * File: 20261229_thread_exit.c
 * Topic: POSIX Thread Termination
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void *thread_function(void *arg)
{
    int id = *(int *)arg;

    printf("Thread %d started\n", id);

    for (int i = 1; i <= 5; i++)
    {
        printf("Thread %d: Count = %d\n", id, i);
        sleep(1);

        if(i == 5){
            printf("Thread %d calling pthread_exit()\n", id);
        } 
    }

//  printf("Thread %d calling pthread_exit()\n", id);

    pthread_exit(NULL);
}

int main(void)
{
    pthread_t thread1, thread2;

    int id1 = 1;
    int id2 = 2;

    printf("Main thread started\n");

    pthread_create(&thread1, NULL, thread_function, &id1);
    pthread_create(&thread2, NULL, thread_function, &id2);

    printf("Main thread waiting for threads\n");

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Both threads terminated\n");

    return 0;
}



/*
gcc -Wall -Wextra -pthread 20261229_002_thread_exit.c -o 002_thread_exit

Output:

Main thread started
Thread 1 started
Thread 1: Count = 1
Thread 2 started
Thread 2: Count = 1
Main thread waiting for threads
Thread 2: Count = 2
Thread 1: Count = 2
Thread 2: Count = 3
Thread 1: Count = 3
Thread 2: Count = 4
Thread 1: Count = 4
Thread 2: Count = 5
Thread 1: Count = 5
Thread 2 calling pthread_exit()
Thread 1 calling pthread_exit()
Both threads terminated

*/

