#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void priorityNonPreemptive(vector<Process>& p) {

    int n = p.size();
    int completed = 0;
    int current_time = 0;

    vector<bool> done(n, false);
    vector<pair<string,int>> gantt;

    while (completed < n) {

        int idx = -1;

        // 🔥 find highest priority (smallest number)
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival_time <= current_time) {

                if (idx == -1) {
                    idx = i;
                }
                else if (p[i].priority < p[idx].priority) {
                    idx = i;
                }
                else if (p[i].priority == p[idx].priority) {
                    if (p[i].arrival_time < p[idx].arrival_time) {
                        idx = i;
                    }
                }
            }
        }

        // idle case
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

        // execute full burst
        p[idx].start_time = current_time;

        current_time += p[idx].burst_time;

        p[idx].completion_time = current_time;
        p[idx].turnaround_time = current_time - p[idx].arrival_time;
        p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
        p[idx].response_time = p[idx].start_time - p[idx].arrival_time;

        gantt.push_back({"P" + to_string(p[idx].pid), current_time});

        done[idx] = true;
        completed++;
    }

    // Gantt print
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

