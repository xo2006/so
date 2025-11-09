// ASSIGNMENT NO.: 8.2
// ROLL NO.: 33127
// SCAN and LOOK Disk Scheduling

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DISK_SIZE 500

void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (arr[i] > arr[j]) {
                int t = arr[i];
                arr[i] = arr[j];
                arr[j] = t;
            }
}

void scan(int req[], int n, int head) {
    int left[DISK_SIZE], right[DISK_SIZE];
    int l = 0, r = 0, seek = 0, cur = head;

    for (int i = 0; i < n; i++) {
        if (req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    right[r++] = DISK_SIZE - 1;

    sort(left, l);
    sort(right, r);

    printf("\n--- SCAN Disk Scheduling ---\nOrder: %d", cur);

    for (int i = 0; i < r; i++) {
        seek += abs(cur - right[i]);
        cur = right[i];
        printf(" -> %d", cur);
    }
    for (int i = l - 1; i >= 0; i--) {
        seek += abs(cur - left[i]);
        cur = left[i];
        printf(" -> %d", cur);
    }

    printf("\nTotal Head Movement = %d", seek);
    printf("\nAverage Seek Distance = %.2f\n", (float)seek / n);
}

void look(int req[], int n, int head) {
    int left[DISK_SIZE], right[DISK_SIZE];
    int l = 0, r = 0, seek = 0, cur = head;

    for (int i = 0; i < n; i++) {
        if (req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    sort(left, l);
    sort(right, r);

    printf("\n--- LOOK Disk Scheduling ---\nOrder: %d", cur);

    for (int i = 0; i < r; i++) {
        seek += abs(cur - right[i]);
        cur = right[i];
        printf(" -> %d", cur);
    }
    for (int i = l - 1; i >= 0; i--) {
        seek += abs(cur - left[i]);
        cur = left[i];
        printf(" -> %d", cur);
    }

    printf("\nTotal Head Movement = %d", seek);
    printf("\nAverage Seek Distance = %.2f\n", (float)seek / n);
}

int main() {
    int requests[] = {20, 229, 39, 450, 18, 145, 120, 380, 20, 250};
    int n = sizeof(requests) / sizeof(requests[0]);
    int head = 185;

    printf("Disk Cylinders: 0–499\nCurrent Head: %d\n", head);
    printf("Request Queue: ");
    for (int i = 0; i < n; i++) printf("%d ", requests[i]);
    printf("\n");

    scan(requests, n, head);
    look(requests, n, head);

    printf("\nConclusion: Algorithm with smaller total head movement is more efficient.\n");
    return 0;
}
