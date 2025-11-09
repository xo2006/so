// pizza_pc.c
// Producer (Mr. Simpson) and Consumer (Joey) using semaphores + mutex
// Compile: gcc -o pizza_pc pizza_pc.c -lpthread

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

int BUFFER_SIZE;
int *buffer;           // circular buffer
int in = 0, out = 0;   // indices
sem_t empty;           // counts empty slots
sem_t full;            // counts full slots
pthread_mutex_t mutex; // protect buffer and indices

int produce_count = 0; // optional global production counter

void print_buffer() {
    printf("[");
    for (int i = 0; i < BUFFER_SIZE; ++i) {
        printf(" %d", buffer[i]);
    }
    printf(" ]\n");
}

void *producer(void *arg) {
    int id = *((int*)arg);
    int item = 0;
    while (1) {
        // produce an item (pizza)
        item = rand() % 100 + 1; // pizza id (1..100)
        sem_wait(&empty);        // wait for empty slot
        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        printf("\nProducer (Mr.Simpson) %d produced pizza %d at index %d\n", id, item, in);
        in = (in + 1) % BUFFER_SIZE;
        print_buffer();

        pthread_mutex_unlock(&mutex);
        sem_post(&full);         // signal item available

        sleep(1 + rand()%2); // simulate production time
    }
    return NULL;
}

void *consumer(void *arg) {
    int id = *((int*)arg);
    int item;
    while (1) {
        sem_wait(&full);         // wait for item
        pthread_mutex_lock(&mutex);

        item = buffer[out];
        buffer[out] = 0; // optional: mark empty for printing
        printf("\nConsumer (Joey) %d consumed pizza %d from index %d\n", id, item, out);
        out = (out + 1) % BUFFER_SIZE;
        print_buffer();

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);        // signal empty slot

        sleep(1 + rand()%3); // simulate consumption time
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int num_producers, num_consumers;
    printf("Enter buffer size (pizza counter capacity): ");
    scanf("%d", &BUFFER_SIZE);
    if (BUFFER_SIZE <= 0) { printf("Invalid buffer size\n"); return 1; }

    printf("Enter number of producers (Mr.Simpson): ");
    scanf("%d", &num_producers);
    printf("Enter number of consumers (Joey): ");
    scanf("%d", &num_consumers);

    buffer = (int*)malloc(sizeof(int) * BUFFER_SIZE);
    for (int i = 0; i < BUFFER_SIZE; ++i) buffer[i] = 0;

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_t *prods = malloc(sizeof(pthread_t) * num_producers);
    pthread_t *cons = malloc(sizeof(pthread_t) * num_consumers);
    int *pids = malloc(sizeof(int) * num_producers);
    int *cids = malloc(sizeof(int) * num_consumers);

    for (int i = 0; i < num_producers; ++i) {
        pids[i] = i+1;
        pthread_create(&prods[i], NULL, producer, &pids[i]);
    }
    for (int i = 0; i < num_consumers; ++i) {
        cids[i] = i+1;
        pthread_create(&cons[i], NULL, consumer, &cids[i]);
    }

    // Let threads run until user stops (Ctrl+C). Optionally you can join.
    for (int i = 0; i < num_producers; ++i) pthread_join(prods[i], NULL);
    for (int i = 0; i < num_consumers; ++i) pthread_join(cons[i], NULL);

    // cleanup (never reached in this infinite-run design)
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);
    free(buffer); free(prods); free(cons); free(pids); free(cids);
    return 0;
}
