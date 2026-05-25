#include <stdio.h>

#include "../include/metrics.h"

void calculateMetrics(PCB processes[],
                      int n) {

    for (int i = 0; i < n; i++) {

        processes[i].turnaroundTime =
            processes[i].completionTime -
            processes[i].arrivalTime;

        processes[i].waitingTime =
            processes[i].turnaroundTime -
            processes[i].burstTime;
    }
}

void printMetrics(PCB processes[],
                  int n) {

    double avgWaiting = 0;

    double avgTurnaround = 0;

    printf("\n=== METRICS ===\n\n");

    for (int i = 0; i < n; i++) {

        avgWaiting +=
            processes[i].waitingTime;

        avgTurnaround +=
            processes[i].turnaroundTime;

        printf("P%d | Waiting: %d | Turnaround: %d\n",
               processes[i].pid,
               processes[i].waitingTime,
               processes[i].turnaroundTime);
    }

    avgWaiting /= n;

    avgTurnaround /= n;

    printf("\nAverage Waiting Time: %.2f\n",
           avgWaiting);

    printf("Average Turnaround Time: %.2f\n",
           avgTurnaround);
}