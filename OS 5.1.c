// banker_safe.c
// Assignment 5.1 - Demonstrate safe / unsafe state using Banker's Algorithm
// Compile: gcc -o banker_safe banker_safe.c
#include <stdio.h>
#include <stdbool.h>

#define MAX 10

void calculateNeed(int P, int R, int need[MAX][MAX], int max[MAX][MAX], int allot[MAX][MAX]) {
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = max[i][j] - allot[i][j];
}

bool isSafe(int P, int R, int avail[MAX], int max[MAX][MAX], int allot[MAX][MAX]) {
    int need[MAX][MAX];
    calculateNeed(P, R, need, max, allot);

    bool finish[MAX] = {false};
    int safeSeq[MAX];
    int work[MAX];
    for (int i = 0; i < R; i++) work[i] = avail[i];

    int count = 0;
    while (count < P) {
        bool found = false;
        for (int p = 0; p < P; p++) {
            if (!finish[p]) {
                int j;
                for (j = 0; j < R; j++)
                    if (need[p][j] > work[j])
                        break;
                if (j == R) {
                    for (int k = 0; k < R; k++)
                        work[k] += allot[p][k];
                    safeSeq[count++] = p;
                    finish[p] = true;
                    found = true;
                }
            }
        }
        if (!found) {
            printf("\nSystem is NOT in a safe state! Deadlock may occur.\n");
            printf("Processes remaining unfinished: ");
            for (int i = 0; i < P; i++)
                if (!finish[i]) printf("P%d ", i);
            printf("\n");
            return false;
        }
    }

    printf("\nSystem is in a SAFE state.\nSafe sequence is: ");
    for (int i = 0; i < P; i++) printf("P%d ", safeSeq[i]);
    printf("\n");
    return true;
}

int main() {
    int P, R;
    printf("Enter number of processes: ");
    scanf("%d", &P);
    printf("Enter number of resources: ");
    scanf("%d", &R);

    int allot[MAX][MAX], max[MAX][MAX], avail[MAX];

    printf("\nEnter Allocation Matrix (%d x %d):\n", P, R);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            scanf("%d", &allot[i][j]);

    printf("\nEnter Max Matrix (%d x %d):\n", P, R);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            scanf("%d", &max[i][j]);

    printf("\nEnter Available Resources (%d): ", R);
    for (int i = 0; i < R; i++)
        scanf("%d", &avail[i]);

    isSafe(P, R, avail, max, allot);

    return 0;
}
