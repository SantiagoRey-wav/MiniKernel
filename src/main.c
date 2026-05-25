#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#include "../include/pcb.h"
#include "../include/queue.h"
#include "../include/sync.h"
#include "../include/metrics.h"

#define NUM_PROCESSES 5
#define NUM_CPUS 2

#define QUANTUM 2

PCB finishedProcesses[NUM_PROCESSES];

int finishedIndex = 0;

int globalTime = 0;

Queue readyQueue;

pthread_mutex_t queueMutex;

pthread_cond_t queueCond;

int processesRemaining = NUM_PROCESSES;

void* cpuWorker(void* arg);

PCB createProcess(int pid) {

    PCB p;

    p.pid = pid;

    p.burstTime = rand() % 5 + 1;

    p.remainingTime = p.burstTime;

    p.arrivalTime = rand() % 10;

    p.priority = rand() % 5 + 1;

    p.waitingTime = 0;

    p.turnaroundTime = 0;

    p.state = NEW;

    return p;
}

const char* stateToString(ProcessState state) {

    switch(state) {

        case NEW:
            return "NEW";

        case READY:
            return "READY";

        case RUNNING:
            return "RUNNING";

        case WAITING:
            return "WAITING";

        case TERMINATED:
            return "TERMINATED";

        default:
            return "UNKNOWN";
    }
}

void printProcess(PCB p) {

    printf("PID:%d | ",
           p.pid);

    printf("Burst:%d | ",
           p.burstTime);

    printf("Remaining:%d | ",
       p.remainingTime);

    printf("Arrival:%d | ",
           p.arrivalTime);

    printf("Priority:%d | ",
           p.priority);

    printf("State:%s\n",
           stateToString(p.state));
}

int compareArrival(const void *a, const void *b) {

    PCB *p1 = (PCB*)a;

    PCB *p2 = (PCB*)b;

    return p1->arrivalTime - p2->arrivalTime;
}

int main() {

    srand(time(NULL));

    pthread_mutex_init(&queueMutex,
                       NULL);

    pthread_cond_init(&queueCond,
                      NULL);

    PCB processes[NUM_PROCESSES];

    initQueue(&readyQueue);

    for (int i = 0; i < NUM_PROCESSES; i++) {

        processes[i] = createProcess(i + 1);
    }

    qsort(processes,
          NUM_PROCESSES,
          sizeof(PCB),
          compareArrival);

    printf("\n=== PROCESS TABLE ===\n\n");

    for (int i = 0; i < NUM_PROCESSES; i++) {

        printProcess(processes[i]);
    }

    pthread_t cpus[NUM_CPUS];

    int cpuIDs[NUM_CPUS];

    for (int i = 0; i < NUM_CPUS; i++) {

        cpuIDs[i] = i + 1;

        pthread_create(&cpus[i],
                       NULL,
                       cpuWorker,
                       &cpuIDs[i]);
    }

    printf("\n=== PROCESS ARRIVALS ===\n\n");

    int currentTime = 0;

    for (int i = 0; i < NUM_PROCESSES; i++) {

        int waitTime =
            processes[i].arrivalTime -
            currentTime;

        if (waitTime > 0) {

            sleep(waitTime);

            globalTime += waitTime;

            currentTime =
                processes[i].arrivalTime;
        }

        pthread_mutex_lock(&queueMutex);

        processes[i].state = READY;

        enqueue(&readyQueue,
                processes[i]);

        printf("[TIME %d] Process %d ARRIVED\n",
               currentTime,
               processes[i].pid);

        printQueue(&readyQueue);

        pthread_cond_signal(&queueCond);

        pthread_mutex_unlock(&queueMutex);
    }

    pthread_mutex_lock(&queueMutex);

    processesRemaining = 0;

    pthread_cond_broadcast(&queueCond);

    pthread_mutex_unlock(&queueMutex);

    for (int i = 0; i < NUM_CPUS; i++) {

        pthread_join(cpus[i],
                     NULL);
    }

    pthread_mutex_destroy(&queueMutex);

    pthread_cond_destroy(&queueCond);

    printf("\nALL PROCESSES FINISHED\n");

    calculateMetrics(finishedProcesses,
                 NUM_PROCESSES);

     printMetrics(finishedProcesses,
             NUM_PROCESSES);

    return 0;
}