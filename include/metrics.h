#ifndef METRICS_H
#define METRICS_H

#include "pcb.h"

void calculateMetrics(PCB processes[],
                      int n);

void printMetrics(PCB processes[],
                  int n);

#endif