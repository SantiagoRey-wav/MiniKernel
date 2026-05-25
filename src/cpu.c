#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#include "../include/queue.h"
#include "../include/sync.h"

#define QUANTUM 2

extern Queue readyQueue;

extern int processesRemaining;

extern int globalTime;

extern PCB finishedProcesses[];

extern int finishedIndex;

void* cpuWorker(void* arg) {

    int cpuID = *(int*)arg;

    while (1) {

        pthread_mutex_lock(&queueMutex);

        while (isEmpty(&readyQueue) &&
               processesRemaining > 0) {

            printf("[CPU %d] Waiting for processes...\n",
                   cpuID);

            pthread_cond_wait(&queueCond,
                              &queueMutex);
        }

        if (processesRemaining <= 0 &&
            isEmpty(&readyQueue)) {

            pthread_mutex_unlock(&queueMutex);

            break;
        }

        PCB current = dequeue(&readyQueue);

        current.state = RUNNING;

        if (!current.started) {

             current.responseTime =
            globalTime -
             current.arrivalTime;

              current.started = 1;
               }

        pthread_mutex_unlock(&queueMutex);

        printf("[CPU %d] Running Process %d\n",
               cpuID,
               current.pid);
        
        
        int executionTime;

            if (current.remainingTime > QUANTUM) {

                executionTime = QUANTUM;

         } else {

            executionTime = current.remainingTime;
             }

printf("[CPU %d] Executing P%d "
       "(Priority:%d) for %d sec\n",
       cpuID,
       current.pid,
       current.priority,
       executionTime);

sleep(executionTime);

globalTime += executionTime;

current.remainingTime -= executionTime;

if (current.remainingTime <= 0) {

    current.state = TERMINATED;

    current.completionTime =
        globalTime;

    printf("[CPU %d] Process %d TERMINATED\n",
           cpuID,
           current.pid);

    finishedProcesses[finishedIndex++] =
        current;

} else {

    current.state = READY;

    applyAging(&readyQueue);

    pthread_mutex_lock(&queueMutex);

    enqueue(&readyQueue,
            current);

    pthread_cond_signal(&queueCond);

    pthread_mutex_unlock(&queueMutex);

    printf("[CPU %d] Process %d PREEMPTED "
           "(Remaining: %d)\n",
           cpuID,
           current.pid,
           current.remainingTime);
}
       
    }

    return NULL;
}