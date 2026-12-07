
#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
using namespace std;

const double ALPHA = 0.1;

struct Process {
    int pid, at, bt;
    int remaining;
    int ct = 0, tat = 0, wt = 0, rt = -1;
    int waiting = 0;
};

struct Segment {
    int pid;
    int start, end;
};

int main() {

    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of processes!\n";
        return 1;
    }

    vector<Process> p(n);

    // Input process details
    for (int i = 0; i < n; i++) {

        p[i].pid = i + 1;

        cout << "Enter Arrival Time and Burst Time for P"
             << i + 1 << ": ";

        cin >> p[i].at >> p[i].bt;

        if (p[i].at < 0 || p[i].bt <= 0) {
            cout << "Invalid input!\n";
            return 1;
        }

        p[i].remaining = p[i].bt;
    }

    int time = 0;
    int completed = 0;

    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    vector<Segment> gantt;

    // Continue until every process completes
    while (completed < n) {

        int idx = -1;
        double highestPriority = -1.0;

        // Find the process with the highest AARS priority
        for (int i = 0; i < n; i++) {

            if (p[i].at <= time && p[i].remaining > 0) {

                double priority =
                    (1.0 / p[i].remaining)
                    + (ALPHA * p[i].waiting);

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

            if (!gantt.empty() && gantt.back().pid == 0) {
                gantt.back().end++;
            } else {
                gantt.push_back({0, time, time + 1});
            }

            time++;
            continue;
        }

        // Record first response time
        if (p[idx].rt == -1) {
            p[idx].rt = time - p[idx].at;
        }

        // Record execution in Gantt chart
        if (!gantt.empty() && gantt.back().pid == p[idx].pid) {
            gantt.back().end++;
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

        // Execute selected process for one time unit
        p[idx].remaining--;
        time++;

        // Check whether process is completed
        if (p[idx].remaining == 0) {

            p[idx].ct = time;

            p[idx].tat =
                p[idx].ct - p[idx].at;

            p[idx].wt =
                p[idx].tat - p[idx].bt;

            totalWT += p[idx].wt;
            totalTAT += p[idx].tat;
            totalRT += p[idx].rt;

            completed++;
        }
    }

    // Display Gantt chart
    cout << "\nAARS Gantt Chart:\n";

    for (auto s : gantt) {

        if (s.pid == 0) {
            cout << "| IDLE (" << s.start
                 << "-" << s.end << ") ";
        } else {
            cout << "| P" << s.pid
                 << " (" << s.start
                 << "-" << s.end << ") ";
        }
    }

    cout << "|\n";

    // Calculate process-to-process switches
    int contextSwitches = 0;
    int previous = -1;

    for (auto s : gantt) {

        if (s.pid == 0) {
            previous = -1;
            continue;
        }

        if (previous != -1 && previous != s.pid) {
            contextSwitches++;
        }

        previous = s.pid;
    }

    // Display process table
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\tRT\n";

    for (int i = 0; i < n; i++) {

        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << "\t"
             << p[i].rt << "\n";
    }

    // Display performance
    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time: "
         << totalWT / n;

    cout << "\nAverage Turnaround Time: "
         << totalTAT / n;

    cout << "\nAverage Response Time: "
         << totalRT / n;

    cout << "\nProcess-to-Process Switches: "
         << contextSwitches << endl;

    return 0;
}
