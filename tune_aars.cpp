
#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Process {
    int pid, at, bt;
    int remaining, waiting = 0;
    int ct = 0, tat = 0, wt = 0, rt = -1;
};

struct Segment {
    int pid, start, end;
};

struct Result {
    double alpha;
    double avgWT, avgTAT, avgRT;
    int maxWT, switches;
};

Result runAARS(vector<Process> p, double alpha) {

    int n = p.size();
    int time = 0, completed = 0;

    vector<Segment> gantt;

    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;
    int maxWT = 0;

    while (completed < n) {

        int idx = -1;
        double highestPriority = -1.0;

        // Select the highest-priority ready process
        for (int i = 0; i < n; i++) {

            if (p[i].at <= time && p[i].remaining > 0) {

                double priority =
                    1.0 / p[i].remaining
                    + alpha * p[i].waiting;

                if (idx == -1 ||
                    priority > highestPriority ||
                    (priority == highestPriority &&
                     p[i].remaining < p[idx].remaining) ||
                    (priority == highestPriority &&
                     p[i].remaining == p[idx].remaining &&
                     p[i].at < p[idx].at)) {

                    highestPriority = priority;
                    idx = i;
                }
            }
        }

        // Handle CPU idle time
        if (idx == -1) {

            int nextArrival = -1;

            for (int i = 0; i < n; i++) {
                if (p[i].remaining > 0 &&
                    (nextArrival == -1 ||
                     p[i].at < nextArrival)) {
                    nextArrival = p[i].at;
                }
            }

            if (!gantt.empty() && gantt.back().pid == 0) {
                gantt.back().end = nextArrival;
            } else {
                gantt.push_back({0, time, nextArrival});
            }

            time = nextArrival;
            continue;
        }

        // Record first response time
        if (p[idx].rt == -1) {
            p[idx].rt = time - p[idx].at;
        }

        // Record execution segment
        if (!gantt.empty() &&
            gantt.back().pid == p[idx].pid) {

            gantt.back().end = time + 1;

        } else {
            gantt.push_back(
                {p[idx].pid, time, time + 1}
            );
        }

        // Increase waiting time of other ready processes
        for (int i = 0; i < n; i++) {

            if (i != idx &&
                p[i].at <= time &&
                p[i].remaining > 0) {

                p[i].waiting++;
            }
        }

        // Execute for one time unit
        p[idx].remaining--;
        time++;

        // Calculate completion metrics
        if (p[idx].remaining == 0) {

            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            totalWT += p[idx].wt;
            totalTAT += p[idx].tat;
            totalRT += p[idx].rt;

            maxWT = max(maxWT, p[idx].wt);

            completed++;
        }
    }

    // Count process-to-process dispatch changes
    int switches = 0;
    int previous = -1;

    for (auto s : gantt) {

        if (s.pid == 0)
            continue;

        if (previous != -1 && previous != s.pid)
            switches++;

        previous = s.pid;
    }

    return {
        alpha,
        totalWT / n,
        totalTAT / n,
        totalRT / n,
        maxWT,
        switches
    };
}

int main() {

    int n;

    cout << "AARS AGING FACTOR OPTIMIZATION\n";
    cout << "Enter number of processes: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of processes!\n";
        return 1;
    }

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {

        processes[i].pid = i + 1;

        cout << "Enter AT and BT for P"
             << i + 1 << ": ";

        cin >> processes[i].at >> processes[i].bt;

        if (processes[i].at < 0 ||
            processes[i].bt <= 0) {

            cout << "Invalid input!\n";
            return 1;
        }

        processes[i].remaining = processes[i].bt;
    }

    double factors[] = {
        0.05, 0.10, 0.20,
        0.50, 1.00, 2.00
    };

    vector<Result> results;

    cout << "\nRunning six AARS experiments...\n";

    for (double alpha : factors) {

        results.push_back(
            runAARS(processes, alpha)
        );
    }

    cout << fixed << setprecision(2);

    cout << "\nAARS OPTIMIZATION RESULTS\n\n";

    cout << "Alpha\tAWT\tATAT\tART\tMaxWT\tSwitches\n";

    for (auto r : results) {

        cout << r.alpha << "\t"
             << r.avgWT << "\t"
             << r.avgTAT << "\t"
             << r.avgRT << "\t"
             << r.maxWT << "\t"
             << r.switches << "\n";
    }

    cout << "\nOptimization completed!\n";

    return 0;
}
