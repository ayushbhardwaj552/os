#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int at; 
    int bt;
    int rt;        // remaining time
    int priority;
    int ct, tat, wt, rt_start;
    bool started = false;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time for P" << p[i].pid << ": ";
        cin >> p[i].at;
        cout << "Enter Burst Time for P" << p[i].pid << ": ";
        cin >> p[i].bt;
        cout << "Enter Priority for P" << p[i].pid << ": ";
        cin >> p[i].priority;

        p[i].rt = p[i].bt;
        p[i].started = false;
    }

    int choice;
    cout << "\nSelect Priority Rule:\n";
    cout << "1. Higher number = Higher Priority\n";
    cout << "2. Lower number  = Higher Priority\n";
    cout << "Enter choice: ";
    cin >> choice;

    cout << "\nGantt Chart: ";

    int time = 0, completed = 0;
    int last = -1;  // to avoid printing duplicate Gantt entries

    while (completed < n) {
        int idx = -1;

        // find highest priority among arrived processes
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].rt > 0) {
                if (idx == -1) idx = i;
                else {
                    if (choice == 1) {  
                        // higher value = higher priority
                        if (p[i].priority > p[idx].priority)
                            idx = i;
                    } else {  
                        // lower value = higher priority
                        if (p[i].priority < p[idx].priority)
                            idx = i;
                    }
                }
            }
        }

        // if no process has arrived yet
        if (idx == -1) {
            time++;
            continue;
        }

        // print Gantt chart
        if (last != p[idx].pid) {
            cout << " P" << p[idx].pid << " ";
            last = p[idx].pid;
        }

        // record response time
        if (!p[idx].started) {
            p[idx].rt_start = time - p[idx].at; 
            p[idx].started = true;
        }

        p[idx].rt--;
        time++;

        if (p[idx].rt == 0) { 
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            completed++;
        }
    }

    // Print results
    cout << "\n\n---------------------------------------------------------------\n";
    cout << "PID\tAT\tBT\tPriority\tCT\tTAT\tWT\tRT\n";
    cout << "---------------------------------------------------------------\n";

    float avgTAT = 0, avgWT = 0;

    for (auto &x : p) {
        cout << x.pid << "\t" << x.at << "\t" << x.bt << "\t" 
             << x.priority << "\t\t" << x.ct << "\t"
             << x.tat << "\t" << x.wt << "\t" << x.rt_start << "\n";

        avgTAT += x.tat;
        avgWT += x.wt;
    }

    cout << "---------------------------------------------------------------\n";
    cout << "Average TAT: " << avgTAT / n << endl;
    cout << "Average WT : " << avgWT / n << endl;

    return 0;
}
