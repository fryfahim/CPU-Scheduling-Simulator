#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void sjf(vector<Process>& p) {
    int n = p.size();
    int completed = 0;
    int current_time = 0;

    vector<bool> is_completed(n, false);

    // 🔥 Store Gantt: {label, end_time}
    vector<pair<string,int>> gantt;

    while (completed != n) {
        int idx = -1;
        int min_bt = INT_MAX;

        // Find shortest job
        for (int i = 0; i < n; i++) {
            if (p[i].arrival_time <= current_time && !is_completed[i]) {
                if (p[i].burst_time < min_bt) {
                    min_bt = p[i].burst_time;
                    idx = i;
                }
            }
        }

        // 🔴 IDLE CASE
        if (idx == -1) {
            current_time++;
            // avoid duplicate idle entries
            if (gantt.empty() || gantt.back().first != "Idle") {
                gantt.push_back({"Idle", current_time});
            } else {
                gantt.back().second = current_time;
            }
        }
        else {
            p[idx].start_time = current_time;

            current_time += p[idx].burst_time;

            // 🔥 Add process to gantt
            gantt.push_back({"P" + to_string(p[idx].pid), current_time});

            p[idx].completion_time = current_time;
            p[idx].turnaround_time = current_time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
            p[idx].response_time = p[idx].start_time - p[idx].arrival_time;

            is_completed[idx] = true;
            completed++;
        }
    }

    // ================= GANTT PRINT =================
    cout << "\nGantt Chart:\n";

    // Top bar
    for (int i = 0; i < gantt.size(); i++) {
        cout << "--------";
    }
    cout << "-\n|";

    // Labels
    for (auto &g : gantt) {
        cout << " " << g.first << " |";
    }

    cout << "\n";

    // Bottom bar
    for (int i = 0; i < gantt.size(); i++) {
        cout << "--------";
    }
    cout << "-\n";

    // Timeline
    cout << "0";
    for (auto &g : gantt) {
        cout << "      " << g.second;
    }
    cout << endl;
}

