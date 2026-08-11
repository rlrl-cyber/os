#include <stdio.h>

int main() {
    
    int n = 4; // number of processes
    int pid[] = {1, 2, 3, 4};
    int at[]  = {0, 1, 2, 3}; 
    int bt[]  = {5, 4, 2, 1};

    int tq = 2; // Time Quantum

    int remaining[4];
    int ct[4], tat[4], wt[4];

    int completed = 0;
    int current_time = 0;
    int i;

    // initialize remaining burst time = burst time
    for (i = 0; i < n; i++) {
        remaining[i] = bt[i];
    }

    while (completed < n) {
        int executed = 0;

        for (i = 0; i < n; i++) {
            
            // process must have arrived and must have remaining time
            if (remaining[i] > 0 && at[i] <= current_time) {

                executed = 1;

                if (remaining[i] > tq) { 
                    current_time += tq;
                    remaining[i] -= tq;
                } 
                else {
                    current_time += remaining[i];
                    ct[i] = current_time;
                    remaining[i] = 0;
                    completed++;
                }
            }
        }

        // CPU idle handling
        if (!executed) {
            current_time++;
        }
    }

    // calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    // print table
    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    return 0;
}


