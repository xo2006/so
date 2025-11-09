// ta_office.c
// Sleeping TA problem (like Sleeping Barber) using semaphores + mutex + pthreads
// Compile: gcc -o ta_office ta_office.c -lpthread

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_CHAIRS 3

int chairs = MAX_CHAIRS;     // number of waiting chairs
int waiting_students = 0;    // count of students waiting
sem_t students_sem;          // counts waiting students (customer semaphore)
sem_t ta_sem;                // TA ready to help a student (barber semaphore)
pthread_mutex_t chair_mutex; // protect waiting_students

// TA thread
void *ta_thread(void *arg) {
    (void)arg;
    while (1) {
        // Sleep until a student is available (customers wait)
        printf("[TA] TA is sleeping (waiting for students)...\n");
        sem_wait(&students_sem); // wait for a student to arrive

        // A student is available; lock chairs to decrement waiting count
        pthread_mutex_lock(&chair_mutex);
        waiting_students--; // TA will take a student from waiting room
        printf("[TA] Student taken from waiting room. Waiting students now = %d\n", waiting_students);
        pthread_mutex_unlock(&chair_mutex);

        // Signal student that TA is ready
        sem_post(&ta_sem);

        // Help the student (simulate time)
        printf("[TA] Helping a student now.\n");
        sleep(2 + rand()%3);
        printf("[TA] Finished helping a student.\n");
    }
    return NULL;
}

// Student thread
void *student_thread(void *arg) {
    int id = *((int*)arg);
    free(arg); // allocated in caller

    printf("[Student %d] Arrived.\n", id);

    pthread_mutex_lock(&chair_mutex);
    if (waiting_students < chairs) {
        // Sit in waiting room
        waiting_students++;
        printf("[Student %d] Sitting in waiting room. Waiting students = %d\n", id, waiting_students);
        pthread_mutex_unlock(&chair_mutex);

        // Notify TA that a student is waiting
        sem_post(&students_sem);

        // Wait until TA is ready for this student
        sem_wait(&ta_sem);

        // Now being helped
        printf("[Student %d] Getting help from TA now.\n", id);
        // After being helped (TA simulates sleep), student thread finishes
        printf("[Student %d] Help finished. Leaving.\n", id);

    } else {
        // No chairs available; student leaves (will try later or leave)
        pthread_mutex_unlock(&chair_mutex);
        printf("[Student %d] No chairs available - will come back later or leave.\n", id);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    int total_students, max_arrival_interval;
    printf("Enter total number of student arrivals to simulate: ");
    scanf("%d", &total_students);
    printf("Enter maximum arrival interval in seconds (e.g., 3): ");
    scanf("%d", &max_arrival_interval);

    // initialize synchronization primitives
    sem_init(&students_sem, 0, 0);
    sem_init(&ta_sem, 0, 0);
    pthread_mutex_init(&chair_mutex, NULL);

    pthread_t ta;
    pthread_create(&ta, NULL, ta_thread, NULL);

    // create student threads arriving at random intervals
    for (int i = 1; i <= total_students; ++i) {
        int *id = malloc(sizeof(int));
        *id = i;
        pthread_t stud;
        pthread_create(&stud, NULL, student_thread, id);

        // detach student threads: they will finish on their own
        pthread_detach(stud);

        int wait_t = 1 + rand() % (max_arrival_interval + 1);
        sleep(wait_t);
    }

    // after all student arrivals have been created, let TA run for some time
    // In a real system TA runs forever; for simulation we sleep then exit.
    printf("\nAll student threads created. Main thread sleeping to allow processing...\n");
    sleep(15);
    printf("Simulation ending (main thread). Note: TA thread is still running in background in this demo.\n");

    // cleanup - (not reached normally because TA is infinite loop)
    sem_destroy(&students_sem);
    sem_destroy(&ta_sem);
    pthread_mutex_destroy(&chair_mutex);

    return 0;
}
