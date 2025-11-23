// SJF  
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct Process{
    int pid, at, bt;
    int ct, tat, wt, rt;
    bool done = false;
};

int main(){
     int n;
    // cin>>n;
    cout<<"Enter the total no of processes: ";
    cin>>n;
    vector<Process>p(n);
    for(int i = 0 ; i<n;i++){
        p[i].pid = i+1;
        cout<<"Enter the arrival time & burst time of Process "<<p[i].pid<<endl;
        cin>>p[i].at>> p[i].bt;

    }    

    int time = 0;
    int complete = 0;

    while(complete < n){
        int idx = -1;
        int mini = 1e9;
        
        // find the minimum element 
        for(int i = 0; i< n; i++){
            if(!p[i].done && mini >p[i].bt && time >= p[i].at){
              mini = p[i].bt;
              idx = i;
            }
        }

        // no process arrive o
        if(idx == -1){
        time++;
        continue;
        }

          // execute the selected process
        time += p[idx].bt;
        p[idx].ct = time;

        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt  = p[idx].tat - p[idx].bt;
        p[idx].rt  = p[idx].wt;   // for non-preemptive, RT = WT

        p[idx].done = true;
        complete++;
    }


     sort(p.begin(), p.end(), [&](Process a, Process b){
        return a.at< b.at;
    }); 
    cout<<"Process   Arrival time   Burst Time  CT  TAT  WT   RT "<<endl;
    for(int i = 0; i< n; i++){
        
        cout<<p[i].pid<<"         "<<p[i].at<<"          "<<p[i].bt<<"           "
         <<p[i].ct<<"         "<<p[i].tat<<"          "<<p[i].wt<<"            "<<p[i].rt;
        //<<p[i].
 
      
        cout<<endl;
}
}