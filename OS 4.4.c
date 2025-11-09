// airline_rw.c
// Readers–Writers problem (Readers priority) – Airline Reservation System
// Compile: gcc -o airline_rw airline_rw.c -lpthread

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int read_count = 0;  // number of active readers
int flight_seats = 5; // shared data (e.g., available seats)

pthread_mutex_t mutex; // protects read_count
sem_t wrt;             // controls access to flight database

void *reader(void *arg) {
    int id = *((int*)arg);
    while (1) {
        // Entry section for reader
        pthread_mutex_lock(&mutex);
        read_count++;
        if (read_count == 1)
            sem_wait(&wrt); // first reader locks writers
        pthread_mutex_unlock(&mutex);

        // Critical section
        printf("[Reader %d] Reading available seats: %d\n", id, flight_seats);
        sleep(1);

        // Exit section
        pthread_mutex_lock(&mutex);
        read_count--;
        if (read_count == 0)
            sem_post(&wrt); // last reader unlocks writer
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }
    return NULL;
}

void *writer(void *arg) {
    int id = *((int*)arg);
    while (1) {
        sem_wait(&wrt); // wait for exclusive access

        // Critical section
        int change = (rand() % 3) - 1; // -1, 0, or +1
        flight_seats += change;
        if (flight_seats < 0) flight_seats = 0;
        printf("[Writer %d] Updated seat availability: %d\n", id, flight_seats);

        sem_post(&wrt);
        sleep(2);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int num_readers, num_writers;

    printf("Enter number of reader threads: ");
    scanf("%d", &num_readers);
    printf("Enter number of writer threads: ");
    scanf("%d", &num_writers);

    pthread_t readers[num_readers], writers[num_writers];
    int rids[num_readers], wids[num_writers];

    pthread_mutex_init(&mutex, NULL);
    sem_init(&wrt, 0, 1);

    // create reader threads
    for (int i = 0; i < num_readers; i++) {
        rids[i] = i + 1;
        pthread_create(&readers[i], NULL, reader, &rids[i]);
    }

    // create writer threads
    for (int i = 0; i < num_writers; i++) {
        wids[i] = i + 1;
        pthread_create(&writers[i], NULL, writer, &wids[i]);
    }

    for (int i = 0; i < num_readers; i++)
        pthread_join(readers[i], NULL);
    for (int i = 0; i < num_writers; i++)
        pthread_join(writers[i], NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&wrt);

    return 0;
}
