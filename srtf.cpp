#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void srtf(vector<Process>& p) {

    int n = p.size();
    int completed = 0;
    int current_time = 0;

    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
        remaining[i] = p[i].burst_time;

    vector<pair<string,int>> gantt;

    while (completed != n) {
        int idx = -1;

        // 🔥 Find process with shortest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].arrival_time <= current_time && remaining[i] > 0) {

                if (idx == -1) {
                    idx = i;
                }
                else if (remaining[i] < remaining[idx]) {
                    idx = i;
                }
                else if (remaining[i] == remaining[idx]) {
                    // 🔥 KEY FIX: prefer LATER arrival (forces preemption)
                    if (p[i].arrival_time > p[idx].arrival_time) {
                        idx = i;
                    }
                }
            }
        }

        // 🔴 IDLE CASE
        if (idx == -1) {
            current_time++;

            if (gantt.empty() || gantt.back().first != "Idle") {
                gantt.push_back({"Idle", current_time});
            } else {
                gantt.back().second = current_time;
            }
            continue;
        }

        // 🟢 First response time
        if (remaining[idx] == p[idx].burst_time) {
            p[idx].start_time = current_time;
        }

        // 🟢 Execute for 1 unit
        remaining[idx]--;
        current_time++;

        // 🟢 Update Gantt
        string label = "P" + to_string(p[idx].pid);

        if (gantt.empty() || gantt.back().first != label) {
            gantt.push_back({label, current_time});
        } else {
            gantt.back().second = current_time;
        }

        // 🟢 If process completes
        if (remaining[idx] == 0) {
            p[idx].completion_time = current_time;
            p[idx].turnaround_time = current_time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
            p[idx].response_time = p[idx].start_time - p[idx].arrival_time;

            completed++;
        }
    }

    // 🔥 Print Gantt Chart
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

