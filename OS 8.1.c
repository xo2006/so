// ASSIGNMENT NO.: 8.1
// ROLL NO.: 33127
// C-SCAN and C-LOOK Disk Scheduling

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DISK_SIZE 500

void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
}

void cscan(int req[], int n, int head) {
    int seek = 0;
    int cur = head;
    int left[DISK_SIZE], right[DISK_SIZE];
    int l = 0, r = 0;

    for (int i = 0; i < n; i++) {
        if (req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    right[r++] = DISK_SIZE - 1; // end of disk

    sort(left, l);
    sort(right, r);

    printf("\n--- C-SCAN Disk Scheduling ---\nOrder: %d", cur);

    for (int i = 0; i < r; i++) {
        seek += abs(cur - right[i]);
        cur = right[i];
        printf(" -> %d", cur);
    }

    // Jump to beginning (circular)
    seek += DISK_SIZE - 1;
    cur = 0;
    printf(" -> 0");

    for (int i = 0; i < l; i++) {
        seek += abs(cur - left[i]);
        cur = left[i];
        printf(" -> %d", cur);
    }

    printf("\nTotal Head Movement = %d", seek);
    printf("\nAverage Seek Distance = %.2f\n", (float)seek / n);
}

void clook(int req[], int n, int head) {
    int seek = 0;
    int cur = head;
    int left[DISK_SIZE], right[DISK_SIZE];
    int l = 0, r = 0;

    for (int i = 0; i < n; i++) {
        if (req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    sort(left, l);
    sort(right, r);

    printf("\n--- C-LOOK Disk Scheduling ---\nOrder: %d", cur);

    for (int i = 0; i < r; i++) {
        seek += abs(cur - right[i]);
        cur = right[i];
        printf(" -> %d", cur);
    }

    // Jump directly to smallest request on left
    if (l > 0) {
        seek += abs(cur - left[0]);
        cur = left[0];
        printf(" -> %d", cur);
        for (int i = 1; i < l; i++) {
            seek += abs(cur - left[i]);
            cur = left[i];
            printf(" -> %d", cur);
        }
    }

    printf("\nTotal Head Movement = %d", seek);
    printf("\nAverage Seek Distance = %.2f\n", (float)seek / n);
}

int main() {
    int requests[] = {10, 229, 39, 400, 18, 145, 120, 480, 20, 250};
    int n = sizeof(requests) / sizeof(requests[0]);
    int head = 85;

    printf("Disk Cylinders: 0–499\nCurrent Head: %d\n", head);
    printf("Request Queue: ");
    for (int i = 0; i < n; i++) printf("%d ", requests[i]);
    printf("\n");

    cscan(requests, n, head);
    clook(requests, n, head);

    printf("\nConclusion: Compare total head movement; smaller value => better performance.\n");
    return 0;
}
