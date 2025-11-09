// parent.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i != n - 1) printf(", ");
    }
    printf("]\n");
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("\nOriginal Array: ");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("Sorted Array (Bubble Sort): ");
    printArray(arr, n);

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // ---- CHILD ----
        printf("\nChild created successfully (PID = %d, PPID = %d)\n", getpid(), getppid());

        // Prepare arguments for execve()
        char *args[n + 2];  // +1 for program name, +1 for NULL
        char arg_buf[n][12];

        args[0] = "./child";  // name of new program to execute

        for (int i = 0; i < n; i++) {
            sprintf(arg_buf[i], "%d", arr[i]);
            args[i + 1] = arg_buf[i];
        }
        args[n + 1] = NULL;

        execve(args[0], args, NULL);
        perror("execve failed");
        exit(1);
    } else {
        // ---- PARENT ----
        printf("\nParent PID: %d | Waiting for child to finish...\n", getpid());
        wait(NULL);
        printf("Parent: Child finished execution.\n");
    }

    return 0;
}
