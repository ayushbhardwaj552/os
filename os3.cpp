// SJF (Premptive ) & SRTF

#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct Process{
    int pid, at, bt;
    int ct, tat, wt, rt;
    int rem;
    bool started = false;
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
        p[i].rem = p[i].bt;
    }  

    int time = 0;
    int complete = 0;
    
    while(complete <  n){
        int idx = -1;
        int mini = 1e9;

        // find min remaining time 
        for(int i = 0; i< n; i++){
            if(p[i].at<= time && p[i].rem > 0  && p[i].rem <mini){
                mini = p[i].rem;
                idx = i;
            }
        }

        if(idx == -1){
            time++; 
            continue;
        }

        // First time execution → Response Time
        if(!p[idx].started) {
            p[idx].rt = time - p[idx].at;
            p[idx].started = true;
        }

        // Execute for 1 unit
        p[idx].rem--;
        time++;

        // If finished
        if(p[idx].rem == 0) {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt  = p[idx].tat - p[idx].bt;
            complete++;
        }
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