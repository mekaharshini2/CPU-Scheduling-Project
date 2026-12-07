
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct Process {
    int pid, at, bt;
    int remaining, ct, tat, wt, rt;
    int firstStart = -1;
};

struct Segment {
    int pid, start, end;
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

    while (completed < n) {
        int idx = -1;

        // Find process with shortest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].remaining > 0) {

                if (idx == -1 ||
                    p[i].remaining < p[idx].remaining ||
                    (p[i].remaining == p[idx].remaining &&
                     p[i].at < p[idx].at)) {

                    idx = i;
                }
            }
        }

        // CPU is idle if no process has arrived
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
        if (p[idx].firstStart == -1) {
            p[idx].firstStart = time;
            p[idx].rt = time - p[idx].at;
        }

        // Execute process for one time unit
        if (!gantt.empty() &&
            gantt.back().pid == p[idx].pid) {

            gantt.back().end++;

        } else {
            gantt.push_back(
                {p[idx].pid, time, time + 1}
            );
        }

        p[idx].remaining--;
        time++;

        // Check completion
        if (p[idx].remaining == 0) {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            totalWT += p[idx].wt;
            totalTAT += p[idx].tat;
            totalRT += p[idx].rt;

            completed++;
        }
    }

    cout << "\nGantt Chart:\n";

    for (auto s : gantt) {
        if (s.pid == 0)
            cout << "| IDLE (" << s.start << "-" << s.end << ") ";
        else
            cout << "| P" << s.pid
                 << " (" << s.start << "-" << s.end << ") ";
    }

    cout << "|\n";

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

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time: "
         << totalWT / n;

    cout << "\nAverage Turnaround Time: "
         << totalTAT / n;

    cout << "\nAverage Response Time: "
         << totalRT / n << endl;

    return 0;
}
