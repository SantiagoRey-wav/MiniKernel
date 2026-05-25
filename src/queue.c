#include <stdio.h>
#include "../include/queue.h"

void initQueue(Queue *q) {

    q->front = 0;

    q->rear = -1;
}

int isEmpty(Queue *q) {

    return q->rear < q->front;
}

void enqueue(Queue *q, PCB p) {

    if (q->rear >= MAX_QUEUE - 1) {

        return;
    }

    int i;

    for (i = q->rear;
         i >= q->front;
         i--) {

        if (q->items[i].priority <= p.priority) {

            break;
        }

        q->items[i + 1] =
            q->items[i];
    }

    q->items[i + 1] = p;

    q->rear++;
}

PCB dequeue(Queue *q) {

    PCB p = q->items[q->front];

    q->front++;

    return p;
}

void printQueue(Queue *q) {

    printf("\nREADY QUEUE:\n");

    for (int i = q->front; i <= q->rear; i++) {

        printf("P%d(pr:%d) ",
       q->items[i].pid,
       q->items[i].priority);
       
    }

    printf("\n\n");
}

void applyAging(Queue *q) {

    for (int i = q->front;
         i <= q->rear;
         i++) {

        if (q->items[i].priority > 1) {

            q->items[i].priority--;
        }
    }
}