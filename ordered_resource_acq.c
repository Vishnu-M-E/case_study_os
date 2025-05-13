#include <stdio.h>
#include <pthread.h>
#include <unistd.h> 

pthread_mutex_t resource_A;
pthread_mutex_t resource_B;

void *task_one(void *arg) {
    printf("Task One: Attempting to acquire resources in order (A then B)\n");
    pthread_mutex_lock(&resource_A);
    printf("Task One: Acquired Resource A\n");
    sleep(1);
    pthread_mutex_lock(&resource_B);
    printf("Task One: Acquired Resource B\n");


    pthread_mutex_unlock(&resource_B);
    printf("Task One: Released Resource B\n");
    pthread_mutex_unlock(&resource_A);
    printf("Task One: Released Resource A\n");
    return NULL;
}

void *task_two(void *arg) {
    printf("Task Two: Attempting to acquire resources in order (A then B)\n");
    pthread_mutex_lock(&resource_A);
    printf("Task Two: Acquired Resource A\n");
    sleep(1);
    pthread_mutex_lock(&resource_B);
    printf("Task Two: Acquired Resource B\n");


    pthread_mutex_unlock(&resource_B);
    printf("Task Two: Released Resource B\n");
    pthread_mutex_unlock(&resource_A);
    printf("Task Two: Released Resource A\n");
    return NULL;
}

int main() {
    pthread_t t1, t2;

    pthread_mutex_init(&resource_A, NULL);
    pthread_mutex_init(&resource_B, NULL);

    pthread_create(&t1, NULL, task_one, NULL);
    pthread_create(&t2, NULL, task_two, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&resource_A);
    pthread_mutex_destroy(&resource_B);

    printf("Main: All tasks completed.\n");
    return 0;
}
