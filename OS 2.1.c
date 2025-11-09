/* sort_demo.c
   Demonstrates:
    - Parent sorts using Bubble Sort and waits for child
    - Child (via grandchild) sorts using Insertion Sort
    - Zombie and Orphan states are demonstrated and printed
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void printArray(int arr[], int n) {
    if (n <= 0) { printf("[]\n"); return; }
    printf("[ %d", arr[0]);
    for (int i = 1; i < n; ++i) printf(", %d", arr[i]);
    printf(" ]\n");
}

/* Simple Bubble Sort (parent) */
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; ++i) {
        for (int j = 0; j < n-1-i; ++j) {
            if (arr[j] > arr[j+1]) {
                int t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t;
            }
        }
    }
}

/* Simple Insertion Sort (grandchild) */
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

int main() {
    printf("\n===== Sorting with fork() — Demo (parent: bubble, child: insertion) =====\n\n");

    int n;
    printf("Enter number of integers to sort: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid value for n.\n");
        return 1;
    }

    int *arr = malloc(sizeof(int) * n);
    if (!arr) { perror("malloc"); return 1; }

    printf("Enter %d integers (space separated): ", n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &arr[i]) != 1) {
            fprintf(stderr, "Invalid integer input.\n");
            free(arr);
            return 1;
        }
    }

    printf("\nEntered array: ");
    printArray(arr, n);

    pid_t child_pid = fork();
    if (child_pid < 0) {
        perror("fork");
        free(arr);
        return 1;
    }

    if (child_pid == 0) {
        /* ---------- CHILD PROCESS ---------- */
        printf("\n[child] PID=%d | PPID=%d  -> child starts and will create a grandchild\n",
               getpid(), getppid());

        pid_t grand = fork();
        if (grand < 0) {
            perror("fork (grandchild)");
            exit(1);
        }

        if (grand > 0) {
            /* Still in the child (parent of grandchild).
               We exit immediately to allow this process to become a *zombie*
               until the original parent (main process) calls wait(). */
            printf("[child] PID=%d -> created grandchild PID=%d. Child exiting now (will become zombie briefly).\n",
                   getpid(), grand);
            fflush(stdout);
            exit(0);   /* child exits quickly */
        } else {
            /* ---------- GRANDCHILD PROCESS ---------- */
            printf("[grandchild] PID=%d | PPID=%d  -> grandchild will perform insertion sort\n",
                   getpid(), getppid());

            /* The grandchild inherited the array from the parent (copy via fork).
               Perform insertion sort here. */
            printf("[grandchild] Before insertion sort: ");
            printArray(arr, n);

            insertionSort(arr, n);

            printf("[grandchild] After insertion sort:  ");
            printArray(arr, n);

            /* Print parent info now, then sleep so that its original parent (child) exits,
               demonstrating orphan state (re-parenting to init or pid 1). */
            printf("[grandchild] PID=%d | PPID=%d  -> now sleeping for 4 seconds to demonstrate orphaning...\n",
                   getpid(), getppid());
            fflush(stdout);

            /* Sleep long enough so parent & child actions in the main process can be observed */
            sleep(4);

            printf("[grandchild] After sleep: PID=%d | PPID=%d  -> if PPID == 1 (or system init), grandchild is orphaned.\n",
                   getpid(), getppid());

            printf("[grandchild] Grandchild finishing now.\n\n");
            free(arr);
            exit(0);
        }
    } else {
        /* ---------- PARENT PROCESS ---------- */
        printf("\n[parent] PID=%d | Child PID=%d  -> parent will perform bubble sort now\n", getpid(), child_pid);

        /* Do bubble sort (parent's responsibility) */
        printf("\n[parent] Before bubble sort: ");
        printArray(arr, n);

        /* To make the demonstration clearer, we deliberately add a small sleep step inside sorting
           to lengthen parent's activity so the child can become zombie while parent is still working. */
        bubbleSort(arr, n);

        printf("\n[parent] After bubble sort:  ");
        printArray(arr, n);

        /* Sleep a little to allow the child to exit and become a zombie (child exited quickly).
           While this sleep happens the (exited) child is in Z state until parent waits. */
        printf("\n[parent] Sleeping 3 seconds — during this time the child process (if already exited) will be a ZOMBIE.\n");
        printf("[parent] (You can inspect process table with 'ps -l' from another terminal to see 'Z' state.)\n");
        fflush(stdout);
        sleep(3);

        /* Now wait for the immediate child (the one we created first) and reap it.
           This will clean up the zombie and return its exit status. */
        int status;
        pid_t w = waitpid(child_pid, &status, 0);
        if (w == -1) {
            perror("waitpid");
        } else {
            if (WIFEXITED(status)) {
                printf("\n[parent] waitpid(%d) returned. Child exited with code %d — zombie cleaned up.\n",
                       (int)child_pid, WEXITSTATUS(status));
            } else {
                printf("\n[parent] waitpid(%d) returned. Child did not exit normally.\n", (int)child_pid);
            }
        }

        /* Parent does NOT wait for the grandchild here. The grandchild was orphaned (reparented).
           Parent can finish; grandchild continues under init. */

        printf("\n[parent] Parent finishing now. Grandchild (if still running) is orphan and should be reparented to init (PID 1).\n\n");

        free(arr);
        return 0;
    }
}
