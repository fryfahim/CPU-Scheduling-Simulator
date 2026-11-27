#ifndef PROCESS_H
#define PROCESS_H

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;   // For SRTF, RR

    int priority;         // For Priority Scheduling

    int start_time;       // For response time
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
};

#endif
