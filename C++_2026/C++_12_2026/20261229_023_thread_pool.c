// POSIX Thread Pool
// Fixed number of worker threads and shared task queue

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_WORKERS 3
#define QUEUE_SIZE 10
#define NUM_TASKS 8

typedef struct
{
    int task_id;
    int data;
} Task;

Task task_queue[QUEUE_SIZE];

int front = 0;
int rear = 0;
int count = 0;
int shutdown_pool = 0;

pthread_mutex_t queue_lock = PTHREAD_MUTEX_INITIALIZER;

pthread_cond_t task_available = PTHREAD_COND_INITIALIZER;
pthread_cond_t queue_not_full = PTHREAD_COND_INITIALIZER;

// Add task to queue
void submit_task(Task task)
{
    pthread_mutex_lock(&queue_lock);

    // Wait while queue is full
    while (count == QUEUE_SIZE)
    {
        pthread_cond_wait(&queue_not_full, &queue_lock);
    }

    task_queue[rear] = task;

    rear = (rear + 1) % QUEUE_SIZE;
    count++;

    printf("Main: Submitted task %d\n", task.task_id);

    // Notify one waiting worker
    pthread_cond_signal(&task_available);

    pthread_mutex_unlock(&queue_lock);
}

// Worker thread
void *worker(void *arg)
{
    int worker_id = *(int *)arg;

    printf("Worker %d: Started.\n", worker_id);

    while (1)
    {
        pthread_mutex_lock(&queue_lock);

        // Wait until a task is available or shutdown is requested
        while (count == 0 && !shutdown_pool)
        {
            pthread_cond_wait(&task_available, &queue_lock);
        }

        // Exit when shutdown is requested and queue is empty
        if (shutdown_pool && count == 0)
        {
            pthread_mutex_unlock(&queue_lock);
            break;
        }

        // Retrieve task
        Task task = task_queue[front];

        front = (front + 1) % QUEUE_SIZE;
        count--;

        pthread_cond_signal(&queue_not_full);

        pthread_mutex_unlock(&queue_lock);

        // Execute task outside critical section
        printf("Worker %d: Executing task %d, data = %d\n",
               worker_id, task.task_id, task.data);

        // Simulate task execution
        int result = task.data * task.data;

        printf("Worker %d: Task %d completed. Result = %d\n",
               worker_id, task.task_id, result);
    }

    printf("Worker %d: Shutting down.\n", worker_id);

    return NULL;
}

int main(void)
{
    pthread_t workers[NUM_WORKERS];
    int worker_ids[NUM_WORKERS];

    int ret;
    int created = 0;

    // Create worker threads
    for (int i = 0; i < NUM_WORKERS; i++)
    {
        worker_ids[i] = i + 1;

        ret = pthread_create(&workers[i], NULL,
                             worker, &worker_ids[i]);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_create: %s\n", strerror(ret));
            goto cleanup;
        }

        created++;
    }

    // Submit tasks
    for (int i = 1; i <= NUM_TASKS; i++)
    {
        Task task;

        task.task_id = i;
        task.data = i * 10;

        submit_task(task);
    }

    printf("\nMain: All tasks submitted.\n");

    // Request graceful shutdown
    pthread_mutex_lock(&queue_lock);

    shutdown_pool = 1;

    pthread_cond_broadcast(&task_available);

    pthread_mutex_unlock(&queue_lock);

    // Wait for workers to finish remaining tasks
    for (int i = 0; i < created; i++)
    {
        ret = pthread_join(workers[i], NULL);

        if (ret != 0)
        {
            fprintf(stderr, "pthread_join: %s\n", strerror(ret));
            return 1;
        }
    }

    printf("\nMain: Thread pool shut down successfully.\n");

    pthread_mutex_destroy(&queue_lock);
    pthread_cond_destroy(&task_available);
    pthread_cond_destroy(&queue_not_full);

    return 0;

cleanup:
    pthread_mutex_lock(&queue_lock);

    shutdown_pool = 1;

    pthread_cond_broadcast(&task_available);
    pthread_cond_broadcast(&queue_not_full);

    pthread_mutex_unlock(&queue_lock);

    for (int i = 0; i < created; i++)
    {
        pthread_join(workers[i], NULL);
    }

    pthread_mutex_destroy(&queue_lock);
    pthread_cond_destroy(&task_available);
    pthread_cond_destroy(&queue_not_full);

    return 1;
}
/*
gcc -Wall -Wextra -pthread \
20261229_023_thread_pool.c \
-o 023_thread_pool

./023_thread_pool

Output:


*/

