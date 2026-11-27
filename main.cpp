#include <bits/stdc++.h>
#include "scheduler.h"
#include "process.h"

using namespace std;

struct GanttBlock {
    string pid;
    int end;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 🔥 Read JSON input from stdin
    string input;
    getline(cin, input);

    // VERY SIMPLE PARSER (you can upgrade later)
    // Expect format:
    // algo RR 2 | 1 0 5 2 | 2 1 3 1

    stringstream ss(input);

    string algo;
    ss >> algo;

    int timeQuantum = 2;
    if (algo == "RR") {
        ss >> timeQuantum;
    }

    vector<Process> p;

    int pid, at, bt, pr;

    while (ss >> pid >> at >> bt >> pr) {
        Process proc;
        proc.pid = pid;
        proc.arrival_time = at;
        proc.burst_time = bt;
        proc.priority = pr;
        proc.remaining_time = bt;
        proc.start_time = -1;
        p.push_back(proc);
    }

    // 🔥 Run algorithm
    if (algo == "FCFS") fcfs(p);
    else if (algo == "SJF") sjf(p);
    else if (algo == "SRTF") srtf(p);
    else if (algo == "RR") roundRobin(p, timeQuantum);
    else if (algo == "PNP") priorityNonPreemptive(p);
    else if (algo == "PP") priorityPreemptive(p);

    // 🔥 Output JSON
    double totalWT = 0, totalTAT = 0, totalRT = 0;

    for (auto &proc : p) {
        totalWT += proc.waiting_time;
        totalTAT += proc.turnaround_time;
        totalRT += proc.response_time;
    }

    int n = p.size();

    cout << "{";
    cout << "\"avgWT\":" << totalWT/n << ",";
    cout << "\"avgTAT\":" << totalTAT/n << ",";
    cout << "\"avgRT\":" << totalRT/n << ",";
    cout << "\"processes\":[";

    for (int i = 0; i < p.size(); i++) {
        cout << "{";
        cout << "\"pid\":" << p[i].pid << ",";
        cout << "\"wt\":" << p[i].waiting_time << ",";
        cout << "\"tat\":" << p[i].turnaround_time;
        cout << "}";
        if (i != p.size()-1) cout << ",";
    }

    cout << "]";
    cout << "}";

    return 0;
}