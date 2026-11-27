#include <bits/stdc++.h>
#include "scheduler.h"

using namespace std;

void mlfq(vector<Process>& p) {

    cout << "\n=== Multilevel Feedback Queue Scheduling ===\n";

    queue<Process> q1, q2, q3;

    for (auto &proc : p) {
        proc.remaining_time = proc.burst_time;
        q1.push(proc);
    }

    int time = 0;
    int completed = 0;
    int n = p.size();

    vector<pair<string,int>> gantt;

    int aging_counter = 0;

    while (completed < n) {

        // 🔵 Q1 (RR, q=2)
        if (!q1.empty()) {
            Process cur = q1.front(); q1.pop();

            int exec = min(2, cur.remaining_time);

            cout << "P" << cur.pid << " runs from "
                 << time << " to " << time + exec << endl;

            time += exec;
            cur.remaining_time -= exec;

            gantt.push_back({"P" + to_string(cur.pid), time});

            if (cur.remaining_time > 0) {
                cout << "P" << cur.pid << " moved from Q1 to Q2\n";
                q2.push(cur);
            } else {
                completed++;
            }
        }

        // 🟡 Q2 (RR, q=4)
        else if (!q2.empty()) {
            Process cur = q2.front(); q2.pop();

            int exec = min(4, cur.remaining_time);

            cout << "P" << cur.pid << " runs from "
                 << time << " to " << time + exec << endl;

            time += exec;
            cur.remaining_time -= exec;

            gantt.push_back({"P" + to_string(cur.pid), time});

            if (cur.remaining_time > 0) {
                cout << "P" << cur.pid << " moved from Q2 to Q3\n";
                q3.push(cur);
            } else {
                completed++;
            }
        }

        // 🔴 Q3 (FCFS + AGING)
        else if (!q3.empty()) {

            // 🔥 Aging BEFORE execution
            if (aging_counter == 2 && !q3.empty()) {
                Process boosted = q3.front();
                q3.pop();

                cout << "Aging applied : P" << boosted.pid << " moved to Q2\n";

                q2.push(boosted);
                aging_counter = 0;
                continue;
            }

            Process cur = q3.front(); q3.pop();

            cout << "P" << cur.pid << " runs from "
                 << time << " to " << time + cur.remaining_time << endl;

            time += cur.remaining_time;
            cur.remaining_time = 0;

            gantt.push_back({"P" + to_string(cur.pid), time});

            completed++;
            aging_counter++;
        }
    }

    // 🔥 Gantt Chart
    cout << "\nGantt Chart:\n";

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


