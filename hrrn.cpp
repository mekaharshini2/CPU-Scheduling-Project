
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct Process {
    int pid, at, bt;
    int ct, tat, wt, rt;
    bool completed = false;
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
    }

    int time = 0;
    int completed = 0;

    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    cout << "\nGantt Chart:\n";

    // Execute until all processes complete
    while (completed < n) {

        int idx = -1;
        double highestRR = -1.0;

        // Find process with highest response ratio
        for (int i = 0; i < n; i++) {

            if (!p[i].completed && p[i].at <= time) {

                int waitingTime = time - p[i].at;

                double responseRatio =
                    (double)(waitingTime + p[i].bt) / p[i].bt;

                if (responseRatio > highestRR) {

                    highestRR = responseRatio;
                    idx = i;
                }
            }
        }

        // If no process has arrived, CPU remains idle
        if (idx == -1) {
            time++;
            continue;
        }

        // Record response time
        p[idx].rt = time - p[idx].at;

        cout << "| P" << p[idx].pid << " ";

        // Non-preemptive execution
        time += p[idx].bt;

        // Calculate performance metrics
        p[idx].ct = time;

        p[idx].tat = p[idx].ct - p[idx].at;

        p[idx].wt = p[idx].tat - p[idx].bt;

        p[idx].completed = true;

        completed++;

        totalWT += p[idx].wt;
        totalTAT += p[idx].tat;
        totalRT += p[idx].rt;
    }

    cout << "|\n";

    // Display results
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

    // Display averages
    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time: "
         << totalWT / n;

    cout << "\nAverage Turnaround Time: "
         << totalTAT / n;

    cout << "\nAverage Response Time: "
         << totalRT / n << endl;

    return 0;
}
