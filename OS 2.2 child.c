// child.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i != n - 1) printf(", ");
    }
    printf("]\n");
}

int main(int argc, char *argv[]) {
    printf("\nChild Process Running...");
    printf("\nPID: %d | PPID: %d\n", getpid(), getppid());

    if (argc < 2) {
        printf("No array data received from parent.\n");
        return 1;
    }

    int n = argc - 1;
    int arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = atoi(argv[i + 1]);
    }

    printf("Received Sorted Array: ");
    printArray(arr, n);

    int key;
    printf("\nEnter element to search: ");
    scanf("%d", &key);

    int index = binarySearch(arr, n, key);

    if (index != -1)
        printf("Element %d found at index %d (0-based indexing)\n", key, index);
    else
        printf("Element %d not found in array.\n", key);

    printf("\nChild Process Completed Successfully.\n\n");
    return 0;
}
