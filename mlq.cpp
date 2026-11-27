#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void multilevelQueue(vector<Process>& p) {

    vector<Process> q1, q2, q3;

    for (auto &proc : p) {
        proc.remaining_time = proc.burst_time;

        if (proc.priority <= 2)
            q1.push_back(proc);
        else if (proc.priority <= 4)
            q2.push_back(proc);
        else
            q3.push_back(proc);
    }

    cout << "\n=== Multilevel Queue Scheduling ===\n";

    int time = 0;
    int completed = 0;
    int n = p.size();

    vector<pair<string,int>> gantt;

    while (completed < n) {

        bool executed = false;

        // 🔵 Q1 → RR (q=2)
        for (auto &cur : q1) {
            if (cur.arrival_time <= time && cur.remaining_time > 0) {

                int exec = min(2, cur.remaining_time);

                cout << "P" << cur.pid << " runs from "
                     << time << " to " << time + exec << endl;

                time += exec;
                cur.remaining_time -= exec;

                gantt.push_back({"P" + to_string(cur.pid), time});

                if (cur.remaining_time == 0) completed++;

                executed = true;
                break;
            }
        }

        // 🟡 Q2 → SJF
        if (!executed) {
            int idx = -1;
            for (int i = 0; i < q2.size(); i++) {
                if (q2[i].arrival_time <= time && q2[i].remaining_time > 0) {
                    if (idx == -1 || q2[i].burst_time < q2[idx].burst_time)
                        idx = i;
                }
            }

            if (idx != -1) {
                auto &cur = q2[idx];

                cout << "P" << cur.pid << " runs from "
                     << time << " to " << time + cur.remaining_time << endl;

                time += cur.remaining_time;
                cur.remaining_time = 0;

                gantt.push_back({"P" + to_string(cur.pid), time});
                completed++;
                executed = true;
            }
        }

        // 🔴 Q3 → FCFS
        if (!executed) {
            int idx = -1;
            for (int i = 0; i < q3.size(); i++) {
                if (q3[i].arrival_time <= time && q3[i].remaining_time > 0) {
                    if (idx == -1 || q3[i].arrival_time < q3[idx].arrival_time)
                        idx = i;
                }
            }

            if (idx != -1) {
                auto &cur = q3[idx];

                cout << "P" << cur.pid << " runs from "
                     << time << " to " << time + cur.remaining_time << endl;

                time += cur.remaining_time;
                cur.remaining_time = 0;

                gantt.push_back({"P" + to_string(cur.pid), time});
                completed++;
                executed = true;
            }
        }

        // ⚫ IDLE
        if (!executed) {
            time++;

            if (gantt.empty() || gantt.back().first != "Idle")
                gantt.push_back({"Idle", time});
            else
                gantt.back().second = time;
        }
    }

    // 🔥 Gantt
    cout << "\nCombined Gantt Chart:\n";

    for (int i = 0; i < gantt.size(); i++) cout << "--------";
    cout << "-\n|";

    for (auto &g : gantt)
        cout << " " << g.first << " |";

    cout << "\n";

    for (int i = 0; i < gantt.size(); i++) cout << "--------";
    cout << "-\n";

    cout << "0";
    for (auto &g : gantt)
        cout << "      " << g.second;

    cout << endl;
}

