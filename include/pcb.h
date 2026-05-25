#ifndef PCB_H
#define PCB_H

typedef enum {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
} ProcessState;

typedef struct {

    int pid;

    int burstTime;

    int arrivalTime;

    int remainingTime;

    int priority;

    int waitingTime;

    int turnaroundTime;

    int completionTime;

    int responseTime;

    int started;


    ProcessState state;

} PCB;

#endif