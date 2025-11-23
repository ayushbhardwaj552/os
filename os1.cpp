// fcfs code 
#include <bits/stdc++.h>
using namespace std;

struct Process{
    int id, at, bt;
    int ct, tat, wt, rt;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    // Input
    for(int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter Arrival Time & Burst Time for P" << i+1 << ": ";
        cin >> p[i].at >> p[i].bt;
    }

    // Sort by arrival time
    sort(p.begin(), p.end(), [&](Process a, Process b){
        return a.at < b.at;
    });

    int time = 0;
    float totalTAT = 0, totalWT = 0;

    for(int i = 0; i < n; i++) {
        // CPU idle until process arrives
        if(time < p[i].at)
            time = p[i].at;

        // Completion time
        time += p[i].bt;
        p[i].ct = time;

        // TAT = CT - AT
        p[i].tat = p[i].ct - p[i].at;

        // WT = TAT - BT
        p[i].wt = p[i].tat - p[i].bt;

        // RT = WT (in FCFS)
        p[i].rt = p[i].wt;

        totalTAT += p[i].tat;
        totalWT += p[i].wt;
    }

    cout << "\n-----------------------------------------------------------\n";
    cout << "PID\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    cout << "-----------------------------------------------------------\n";

    for(auto &x : p) {
        cout << x.id << "\t" << x.at << "\t" << x.bt << "\t"
             << x.ct << "\t" << x.tat << "\t" << x.wt << "\t" << x.rt << "\n";
    }

    cout << "-----------------------------------------------------------\n";
    cout << "Average TAT = " << totalTAT / n << endl;
    cout << "Average WT  = " << totalWT / n << endl;

    return 0;
}
