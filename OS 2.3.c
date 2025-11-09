#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

/* Function to check if a number is prime */
int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    // Error checking for valid argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive integer>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Error: Please enter a positive integer greater than 0.\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // ---------- CHILD PROCESS ----------
        printf("\n[Child] Process started. PID: %d | PPID: %d\n", getpid(), getppid());
        printf("[Child] Generating first %d prime numbers:\n", n);

        int count = 0, num = 2;
        while (count < n) {
            if (isPrime(num)) {
                printf("%d ", num);
                fflush(stdout); // ensure output is printed immediately
                count++;
            }
            num++;
        }
        printf("\n[Child] Prime sequence generation complete.\n");
        exit(0);
    }
    else {
        // ---------- PARENT PROCESS ----------
        printf("\n[Parent] PID: %d | Waiting for child (PID: %d)...\n", getpid(), pid);
        wait(NULL); // wait for child to finish
        printf("[Parent] Child process completed. Parent exiting.\n\n");
    }

    return 0;
}
