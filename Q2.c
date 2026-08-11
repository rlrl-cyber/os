
#include <stdio.h>

int main() {
    int n = 4;   // number of processes

    int pid[] = {1, 2, 3, 4};        // Process IDs
    int at[]  = {0, 2, 4, 5};        // Arrival Times
    int bt[]  = {7, 4, 1, 4};        // Burst Times

    int ct[n], tat[n], wt[n];
    int done[n];   // to track completion

    int i;
    int completed = 0, current_time = 0;
    int smallest, flag;

    // initialize done[] = 0
    for (i = 0; i < n; i++) {
        done[i] = 0;
    }

    // Scheduling loop
    while (completed < n) {

        smallest = -1;
        flag = 0;

        // Find available shortest process
        for (i = 0; i < n; i++) {
        	//
            if (!done[i] && at[i] <= current_time) {
                if (smallest == -1 || bt[i] < bt[smallest]) {
                    smallest = i;
                    flag = 1;
                }
            }
        }

        // If no process arrived ? CPU idle
        if (!flag) {
            current_time++;
            continue;
        }

        // Execute selected process
        current_time += bt[smallest];
        ct[smallest] = current_time;
        done[smallest] = 1;
        completed++;
    }

    // Calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i]  = tat[i] - bt[i];
    }

    // Print result
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

  

    return 0;
}


