#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <vector>
#include "process.h"

using namespace std;


void fcfs(vector<Process>& processes);
void sjf(vector<Process>& processes);
void srtf(vector<Process>& p);
void roundRobin(vector<Process>& p, int quantum);
void priorityNonPreemptive(vector<Process>& p);
void priorityPreemptive(vector<Process>& p);
void multilevelQueue(vector<Process>& p);
void mlfq(vector<Process>& p);


#endif

extern int GLOBAL_TQ;
