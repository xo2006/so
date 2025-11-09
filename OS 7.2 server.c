// ASSIGNMENT NO.: 7(B)
// ROLL NO.: 33127
// Server Process using Shared Memory

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <unistd.h>

#define SHM_KEY 1234
#define SHM_SIZE 1024

int main() {
    int shmid;
    char *shm_ptr;

    // Create shared memory
    shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget failed");
        exit(EXIT_FAILURE);
    }

    // Attach memory to process
    shm_ptr = (char *)shmat(shmid, NULL, 0);
    if (shm_ptr == (char *)-1) {
        perror("shmat failed");
        exit(EXIT_FAILURE);
    }

    const char message[] = "Hello Client! Message from Server.";
    strncpy(shm_ptr, message, SHM_SIZE);

    printf("Server: Message written to shared memory.\n");
    printf("Press Enter to detach and remove shared memory...\n");
    getchar();

    // Detach and cleanup
    shmdt(shm_ptr);
    shmctl(shmid, IPC_RMID, NULL);

    printf("Server: Shared memory removed successfully.\n");
    return 0;
}
