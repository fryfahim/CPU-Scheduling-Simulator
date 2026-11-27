#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void priorityPreemptive(vector<Process>& p) {
    int n = p.size();
    int completed = 0, current_time = 0;

    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
        remaining[i] = p[i].burst_time;

    vector<pair<string,int>> gantt;

    while (completed != n) {
        int idx = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].arrival_time <= current_time && remaining[i] > 0) {

                if (idx == -1 ||
                    p[i].priority < p[idx].priority ||
                    (p[i].priority == p[idx].priority && p[i].arrival_time < p[idx].arrival_time)) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
    current_time++;

    // 🔥 ADD THIS BLOCK
    if (gantt.empty() || gantt.back().first != "Idle") {
        gantt.push_back({"Idle", current_time});
    } else {
        gantt.back().second = current_time;
    }

    continue;
}

        // first response
        if (remaining[idx] == p[idx].burst_time) {
            p[idx].start_time = current_time;
        }

        remaining[idx]--;
        current_time++;

        string label = "P" + to_string(p[idx].pid);

        if (gantt.empty() || gantt.back().first != label) {
            gantt.push_back({label, current_time});
        } else {
            gantt.back().second = current_time;
        }

        if (remaining[idx] == 0) {
            p[idx].completion_time = current_time;
            p[idx].turnaround_time = current_time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
            p[idx].response_time = p[idx].start_time - p[idx].arrival_time;

            completed++;
        }
    }

    // Print Gantt
    cout << "\nGantt Chart:\n";
    for (int i = 0; i < gantt.size(); i++) cout << "--------";
    cout << "-\n|";

    for (auto &g : gantt) cout << " " << g.first << " |";

    cout << "\n";
    for (int i = 0; i < gantt.size(); i++) cout << "--------";
    cout << "-\n";

    cout << "0";
    for (auto &g : gantt) cout << "      " << g.second;
    cout << endl;
}

