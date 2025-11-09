// file_prod_cons.c
// Producer-Consumer synchronization using mutex + binary semaphores + file
// Compile: gcc -o file_prod_cons file_prod_cons.c -lpthread

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

pthread_mutex_t mutex;
sem_t empty, full; // binary semaphores

FILE *fp;

void *producer(void *arg) {
    int id = *((int*)arg);
    srand(time(NULL) + id);
    while (1) {
        // generate random integer 0–9
        int value = rand() % 10;

        // wait if consumer hasn’t consumed last value
        sem_wait(&empty);

        pthread_mutex_lock(&mutex);
        fp = fopen("data.txt", "a");
        if (!fp) {
            perror("File open error");
            pthread_mutex_unlock(&mutex);
            sem_post(&full);
            continue;
        }

        fprintf(fp, "%d\n", value);
        fclose(fp);
        printf("[Producer] Generated: %d\n", value);
        pthread_mutex_unlock(&mutex);

        sem_post(&full); // notify consumer

        // random sleep between 0–100 ms
        usleep((rand() % 101) * 1000);
    }
    return NULL;
}

void *consumer(void *arg) {
    int last_consumed_lines = 0;
    while (1) {
        sem_wait(&full);

        pthread_mutex_lock(&mutex);
        fp = fopen("data.txt", "r");
        if (!fp) {
            perror("File open error");
            pthread_mutex_unlock(&mutex);
            sem_post(&empty);
            continue;
        }

        int value, line_count = 0;
        while (fscanf(fp, "%d", &value) != EOF) line_count++;
        rewind(fp);

        // consume only the newly added values
        int counter = 0;
        while (fscanf(fp, "%d", &value) != EOF) {
            if (counter++ >= last_consumed_lines)
                printf("[Consumer] Consumed: %d\n", value);
        }
        last_consumed_lines = line_count;
        fclose(fp);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        usleep(50000); // simulate consumption delay (50 ms)
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;
    int pid = 1;

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, 1); // producer starts first
    sem_init(&full, 0, 0);

    // clear file at start
    fp = fopen("data.txt", "w");
    if (fp) fclose(fp);

    pthread_create(&prod, NULL, producer, &pid);
    pthread_create(&cons, NULL, consumer, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}
