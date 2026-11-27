#include <bits/stdc++.h>
#include "scheduler.h"
#include "compare.h"

using namespace std;

// 🔥 Structure to store results
struct Result {
    string name;
    double avgWT;
    double avgTAT;
    double avgRT;
};

// 🔥 Helper to calculate averages
Result calculate(string name, vector<Process> p) {
    double totalWT = 0, totalTAT = 0, totalRT = 0;

    for (auto &proc : p) {
        totalWT += proc.waiting_time;
        totalTAT += proc.turnaround_time;
        totalRT += proc.response_time;
    }

    int n = p.size();

    return {
        name,
        totalWT / n,
        totalTAT / n,
        totalRT / n
    };
}

// 🔥 MAIN COMPARISON FUNCTION
void compareAll(vector<Process> processes) {

    vector<Result> results;

    // FCFS
    {
        auto temp = processes;
        fcfs(temp);
        results.push_back(calculate("FCFS", temp));
    }

    // SJF
    {
        auto temp = processes;
        sjf(temp);
        results.push_back(calculate("SJF", temp));
    }

    // SRTF
    {
        auto temp = processes;
        srtf(temp);
        results.push_back(calculate("SRTF", temp));
    }

    // RR
    {
    auto temp = processes;

    int choice;
    cout << "\nRound Robin Time Quantum:\n";
    cout << "1. Use previous value (TQ = " << GLOBAL_TQ << ")\n";
    cout << "2. Enter new value\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 2) {
        cout << "Enter new Time Quantum: ";
        cin >> GLOBAL_TQ;
    }

    roundRobin(temp, GLOBAL_TQ);
    results.push_back(calculate("RR", temp));
}

    // Priority Non-Preemptive
    {
        auto temp = processes;
        priorityNonPreemptive(temp);
        results.push_back(calculate("Priority-NP", temp));
    }

    // Priority Preemptive
    {
        auto temp = processes;
        priorityPreemptive(temp);
        results.push_back(calculate("Priority-P", temp));
    }

    // 🔥 PRINT TABLE
    cout << "\n\n===== ALGORITHM COMPARISON =====\n\n";

    cout << left << setw(15) << "Algorithm"
         << setw(20) << "Avg Waiting Time"
         << setw(20) << "Avg Turnaround"
         << setw(20) << "Avg Response" << endl;

    cout << "-------------------------------------------------------------\n";

    for (auto &r : results) {
        cout << left << setw(15) << r.name
             << setw(20) << r.avgWT
             << setw(20) << r.avgTAT
             << setw(20) << r.avgRT << endl;
    }

    cout << endl;
}

