#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void roundRobin(vector<Process>& p, int quantum) {
    int n = p.size();
    int current_time = 0;
    int completed = 0;

    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
        remaining[i] = p[i].burst_time;

    queue<int> q;
    vector<bool> inQueue(n, false);

    vector<pair<string,int>> gantt;

    // 🔥 push processes that arrive at time 0
    for (int i = 0; i < n; i++) {
        if (p[i].arrival_time == 0) {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (completed != n) {

        // 🔴 If queue empty → CPU idle
        if (q.empty()) {
            current_time++;

            if (gantt.empty() || gantt.back().first != "Idle") {
                gantt.push_back({"Idle", current_time});
            } else {
                gantt.back().second = current_time;
            }

            // check new arrivals
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && p[i].arrival_time <= current_time) {
                    q.push(i);
                    inQueue[i] = true;
                }
            }

            continue;
        }

        int idx = q.front();
        q.pop();

        // 🟢 first response time
        if (remaining[idx] == p[idx].burst_time) {
            p[idx].start_time = current_time;
        }

        int exec_time = min(quantum, remaining[idx]);

        // 🟢 execute process
        for (int t = 0; t < exec_time; t++) {
            current_time++;
            remaining[idx]--;

            // Gantt update
            string label = "P" + to_string(p[idx].pid);

            if (gantt.empty() || gantt.back().first != label) {
                gantt.push_back({label, current_time});
            } else {
                gantt.back().second = current_time;
            }

            // check new arrivals during execution
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && p[i].arrival_time <= current_time) {
                    q.push(i);
                    inQueue[i] = true;
                }
            }

            if (remaining[idx] == 0) break;
        }

        // 🟢 if finished
        if (remaining[idx] == 0) {
            p[idx].completion_time = current_time;
            p[idx].turnaround_time = current_time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
            p[idx].response_time = p[idx].start_time - p[idx].arrival_time;

            completed++;
        }
        else {
            // 🔁 put back in queue
            q.push(idx);
        }
    }

    // 🔥 PRINT GANTT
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

