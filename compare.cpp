
#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

const double ALPHA = 0.05;

struct Process {
    int pid, at, bt;
    int remaining;
    int ct = 0, tat = 0, wt = 0, rt = -1;
    int waiting = 0;
};

struct Segment {
    int pid, start, end;
};

struct Result {
    string name;
    vector<Process> p;
    vector<Segment> gantt;
    double avgWT = 0, avgTAT = 0, avgRT = 0;
    int switches = 0;
};

void addSegment(vector<Segment>& g, int pid, int time) {
    if (!g.empty() && g.back().pid == pid) {
        g.back().end = time + 1;
    } else {
        g.push_back({pid, time, time + 1});
    }
}

Result simulate(vector<Process> input, string name) {

    Result r;
    r.name = name;
    r.p = input;

    int n = r.p.size();
    int time = 0, completed = 0;

    bool preemptive = (name == "SRTF" || name == "AARS");

    while (completed < n) {

        int idx = -1;
        double best = -1e18;

        for (int i = 0; i < n; i++) {

            if (r.p[i].at > time || r.p[i].remaining <= 0)
                continue;

            double score;

            if (name == "SJF") {
                score = -r.p[i].bt;
            }
            else if (name == "SRTF") {
                score = -r.p[i].remaining;
            }
            else if (name == "HRRN") {
                int wait = time - r.p[i].at;
                score = (double)(wait + r.p[i].bt) / r.p[i].bt;
            }
            else {
                score = 1.0 / r.p[i].remaining
                        + ALPHA * r.p[i].waiting;
            }

            bool choose = false;

            if (idx == -1 || score > best) {
                choose = true;
            }
            else if (score == best) {
                if (r.p[i].at < r.p[idx].at)
                    choose = true;
                else if (r.p[i].at == r.p[idx].at &&
                         r.p[i].pid < r.p[idx].pid)
                    choose = true;
            }

            if (choose) {
                idx = i;
                best = score;
            }
        }

        // No process is ready
        if (idx == -1) {
            int nextArrival = -1;

            for (int i = 0; i < n; i++) {
                if (r.p[i].remaining > 0 &&
                    (nextArrival == -1 ||
                     r.p[i].at < nextArrival)) {
                    nextArrival = r.p[i].at;
                }
            }

            int idleDuration = nextArrival - time;

            if (!r.gantt.empty() && r.gantt.back().pid == 0) {
                r.gantt.back().end = nextArrival;
            } else {
                r.gantt.push_back({0, time, nextArrival});
            }

            time = nextArrival;
            continue;
        }

        // First response time
        if (r.p[idx].rt == -1)
            r.p[idx].rt = time - r.p[idx].at;

        if (preemptive) {

            addSegment(r.gantt, r.p[idx].pid, time);

            // Other ready processes accumulate waiting time
            if (name == "AARS") {
                for (int i = 0; i < n; i++) {
                    if (i != idx &&
                        r.p[i].at <= time &&
                        r.p[i].remaining > 0) {
                        r.p[i].waiting++;
                    }
                }
            }

            r.p[idx].remaining--;
            time++;
        }
        else {

            int duration = r.p[idx].remaining;

            if (!r.gantt.empty() &&
                r.gantt.back().pid == r.p[idx].pid) {
                r.gantt.back().end = time + duration;
            } else {
                r.gantt.push_back(
                    {r.p[idx].pid, time, time + duration}
                );
            }

            time += duration;
            r.p[idx].remaining = 0;
        }

        // Check completion
        if (r.p[idx].remaining == 0) {

            r.p[idx].ct = time;
            r.p[idx].tat = time - r.p[idx].at;
            r.p[idx].wt = r.p[idx].tat - r.p[idx].bt;

            completed++;
        }
    }

    double totalWT = 0, totalTAT = 0, totalRT = 0;

    for (auto x : r.p) {
        totalWT += x.wt;
        totalTAT += x.tat;
        totalRT += x.rt;
    }

    r.avgWT = totalWT / n;
    r.avgTAT = totalTAT / n;
    r.avgRT = totalRT / n;

    // Count process-to-process dispatch changes.
    // Idle intervals are not counted.
    int previous = -1;

    for (auto s : r.gantt) {
        if (s.pid == 0)
            continue;

        if (previous != -1 && previous != s.pid)
            r.switches++;

        previous = s.pid;
    }

    return r;
}

void display(Result r) {

    cout << "\n====================================\n";
    cout << r.name << " SCHEDULING\n";
    cout << "====================================\n";

    cout << "Gantt Chart:\n";

    for (auto s : r.gantt) {
        if (s.pid == 0)
            cout << "| IDLE (" << s.start << "-" << s.end << ") ";
        else
            cout << "| P" << s.pid << " (" 
                 << s.start << "-" << s.end << ") ";
    }

    cout << "|\n";

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\tRT\n";

    for (auto x : r.p) {
        cout << "P" << x.pid << "\t"
             << x.at << "\t"
             << x.bt << "\t"
             << x.ct << "\t"
             << x.tat << "\t"
             << x.wt << "\t"
             << x.rt << "\n";
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage WT: " << r.avgWT;
    cout << "\nAverage TAT: " << r.avgTAT;
    cout << "\nAverage RT: " << r.avgRT;
    cout << "\nProcess-to-process switches: "
         << r.switches << "\n";
}

int main() {

    int n;

    cout << "====================================\n";
    cout << " CPU SCHEDULING COMPARISON PROJECT\n";
    cout << "====================================\n";

    cout << "Enter number of processes: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of processes!\n";
        return 1;
    }

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {

        processes[i].pid = i + 1;

        cout << "\nEnter Arrival Time and Burst Time for P"
             << i + 1 << ": ";

        cin >> processes[i].at >> processes[i].bt;

        if (processes[i].at < 0 || processes[i].bt <= 0) {
            cout << "Invalid input!\n";
            return 1;
        }

        processes[i].remaining = processes[i].bt;
    }

    vector<string> algorithms = {
        "SJF", "SRTF", "HRRN", "AARS"
    };

    vector<Result> results;

    for (string algorithm : algorithms) {
        results.push_back(simulate(processes, algorithm));
    }

    for (auto r : results) {
        display(r);
    }

    cout << "\n\n====================================\n";
    cout << " FINAL PERFORMANCE COMPARISON\n";
    cout << "====================================\n";

    cout << fixed << setprecision(2);

    cout << "\nAlgorithm\tAWT\tATAT\tART\tSwitches\n";

    for (auto r : results) {
        cout << r.name << "\t\t"
             << r.avgWT << "\t"
             << r.avgTAT << "\t"
             << r.avgRT << "\t"
             << r.switches << "\n";
    }

    return 0;
}
