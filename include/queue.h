#ifndef QUEUE_H
#define QUEUE_H

#include "pcb.h"

#define MAX_QUEUE 100

typedef struct {

    PCB items[MAX_QUEUE];

    int front;

    int rear;

} Queue;

void initQueue(Queue *q);

int isEmpty(Queue *q);

void enqueue(Queue *q, PCB p);

PCB dequeue(Queue *q);

#endif

void printQueue(Queue *q);

void applyAging(Queue *q);