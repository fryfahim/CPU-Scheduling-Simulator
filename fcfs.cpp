#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

bool compareArrival(Process a, Process b) {
    return a.arrival_time < b.arrival_time;
}

void fcfs(vector<Process>& p) {
    sort(p.begin(), p.end(), compareArrival);

    int current_time = 0;

    for (int i = 0; i < p.size(); i++) {

    if (current_time < p[i].arrival_time) {
        current_time = p[i].arrival_time;
    }

    p[i].start_time = current_time;

    current_time += p[i].burst_time;

    p[i].completion_time = current_time;
    p[i].turnaround_time = p[i].completion_time - p[i].arrival_time;
    p[i].waiting_time = p[i].turnaround_time - p[i].burst_time;
    p[i].response_time = p[i].start_time - p[i].arrival_time;
}
}

