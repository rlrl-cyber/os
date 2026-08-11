#include <stdio.h>

int main() {
    int n = 4;
    int pid[] = {1, 2, 3, 4};          // Process IDs: P1, P2, P3, P4
    int at[]  = {0, 1, 2, 3};          // Arrival Times
    int bt[]  = {5, 3, 8, 6};          // Burst Times

    int ct[4], tat[4], wt[4];
    int i;
    int current_time = 0;

    // FCFS scheduling (Assuming already sorted by arrival time)
    for (i = 0; i < n; i++) {
        if (current_time < at[i]) {
            current_time = at[i];   // CPU idle until the process arrives
        }

        current_time += bt[i];
        ct[i] = current_time;       // Completion time
    }

    // Calculate Turnaround Time and Waiting Time
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];     // Turnaround Time
        wt[i]  = tat[i] - bt[i];    // Waiting Time
    }

    // Display results
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }



    return 0;
}

