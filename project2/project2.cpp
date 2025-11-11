// Implements the Banker's algorithm safety and request check for the project input format.
// @uther Messi Banzusabe
// CS 3113 Project 3: Operating systems.
// Simple CPU scheduler simulator
// Scheduling policy implemented:
// - Preemptive priority scheduling where higher numeric priority value means higher priority
// - Among processes with the same priority, use Round-Robin with the provided time quantum
// - If a higher-priority process arrives, it immediately preempts the running process

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <deque>
#include <algorithm>
#include <numeric>
#include <limits>
#include <climits>
using namespace std;

// Structure to represent a process control block
struct PCB {
    string id;
    int priority;
    int burst_time;
    int arrival_time;
    int remaining_time;
    int completion_time = -1;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    char dummy;
    int time_quantum;
    vector<PCB> processes;

    // Read time quantum from standard input (format: q <number>)
    if (!(cin >> dummy >> time_quantum)) return 0;

    // Read processes from standard input: id priority burst arrival
    string id;
    while (cin >> id) {
        PCB p;
        p.id = id;
        cin >> p.priority >> p.burst_time >> p.arrival_time;
        p.remaining_time = p.burst_time;
        processes.push_back(p);
    }

    int n = (int)processes.size();
    if (n == 0) return 0;

    // Keep arrival order: indices sorted by arrival time (stable)
    vector<int> byArrival(n);
    iota(byArrival.begin(), byArrival.end(), 0);
    stable_sort(byArrival.begin(), byArrival.end(), [&](int a, int b) {
        return processes[a].arrival_time < processes[b].arrival_time;
    });

    // Ready queues per priority (deque to support RR)
    map<int, deque<int>> ready; // key = priority, value = deque of process indices

    int nextArrivalIdx = 0; // index into byArrival
    int completed = 0;
    int current_time = 0;
    long long busy_time = 0;

    // helper to add arrivals up to time t (inclusive of arrival == t)
    auto addArrivalsUpTo = [&](int t) {
        while (nextArrivalIdx < n && processes[byArrival[nextArrivalIdx]].arrival_time <= t) {
            int idx = byArrival[nextArrivalIdx];
            ready[processes[idx].priority].push_back(idx);
            nextArrivalIdx++;
        }
    };

    // We'll record timeline entries as tuples (start, end, -1 for Idle or process index)
    struct Entry { int s,e; int pid; }; // pid == -1 => Idle
    vector<Entry> timeline;

    // Initialize: if there are arrivals at time 0, add them; else we'll idle until first arrival
    addArrivalsUpTo(0);

    while (completed < n) {
        if (ready.empty()) {
            // Idle until next arrival
            if (nextArrivalIdx < n) {
                int nextArrivalTime = processes[byArrival[nextArrivalIdx]].arrival_time;
                if (current_time < nextArrivalTime) {
                    timeline.push_back({current_time, nextArrivalTime, -1});
                    current_time = nextArrivalTime;
                }
                addArrivalsUpTo(current_time);
                continue;
            } else break; // no processes left
        }

        // pick highest priority (map sorted ascending -> rbegin for max priority)
        auto it = ready.rbegin();
        int prio = it->first;
        deque<int>& q = it->second;
        int pid = q.front();
        q.pop_front();
        if (q.empty()) ready.erase(prio); // will remove empty later; careful with iterators

        // decide how long to run this process now
        int run_for = min(time_quantum, processes[pid].remaining_time);

        // determine earliest arrival time of any process that has priority > prio
        int earliestHigherArrival = INT_MAX;
        if (nextArrivalIdx < n) {
            for (int k = nextArrivalIdx; k < n; ++k) {
                int idx = byArrival[k];
                if (processes[idx].priority > prio) {
                    earliestHigherArrival = processes[idx].arrival_time;
                    break; // byArrival is ordered by time, so first such is earliest
                }
            }
        }

        int potential_end = current_time + run_for;
        int actual_end = potential_end;

        if (earliestHigherArrival <= current_time) {
            // a higher priority process is already in ready (shouldn't happen because ready holds those), but handle defensively
            actual_end = current_time; // don't run
        } else if (earliestHigherArrival < potential_end) {
            // preempted by higher-priority arrival
            actual_end = earliestHigherArrival;
        }

        // run from current_time to actual_end (may be zero length)
        if (actual_end > current_time) {
            int dur = actual_end - current_time;
            timeline.push_back({current_time, actual_end, pid});
            processes[pid].remaining_time -= dur;
            busy_time += dur;
            current_time = actual_end;
            // add any arrivals that happened at or before current_time
            addArrivalsUpTo(current_time);
        } else {
            // no time progressed (rare). To avoid infinite loop, add arrivals and continue
            addArrivalsUpTo(current_time);
            // put process back to queue (no progress)
            ready[prio].push_back(pid);
            continue;
        }

        // If process finished, record completion time
        if (processes[pid].remaining_time == 0) {
            processes[pid].completion_time = current_time;
            completed++;
        } else {
            // Not finished. If we consumed its whole time quantum (or were preempted), requeue it at the back
            ready[processes[pid].priority].push_back(pid);
        }
    }

    // Merge consecutive timeline entries for the same pid (or Idle) to make output cleaner
    vector<Entry> merged;
    for (auto &e : timeline) {
        if (merged.empty()) merged.push_back(e);
        else {
            Entry &last = merged.back();
            if (last.pid == e.pid && last.e == e.s) {
                last.e = e.e; // extend
            } else merged.push_back(e);
        }
    }

    // Print merged timeline
    for (auto &e : merged) {
        if (e.pid == -1) {
            cout << "Time " << e.s << "-" << e.e << ": Idle\n";
        } else {
            cout << "Time " << e.s << "-" << e.e << ": "
                 << processes[e.pid].id << " (Priority " << processes[e.pid].priority << ")\n";
        }
    }

    cout << "\nTurnaround Time\n";
    for (int i = 0; i < n; ++i) {
        int tat = processes[i].completion_time - processes[i].arrival_time;
        cout << processes[i].id << " = " << tat << "\n";
    }

    cout << "\nWaiting Time\n";
    for (int i = 0; i < n; ++i) {
        int tat = processes[i].completion_time - processes[i].arrival_time;
        int wt = tat - processes[i].burst_time;
        cout << processes[i].id << " = " << wt << "\n";
    }

    cout << "\nCPU Utilization Time\n";
    cout << busy_time << "/" << current_time << "\n";

    return 0;
}
