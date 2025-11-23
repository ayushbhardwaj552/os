// Round robbin sheduling 
#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>
using namespace std;

struct Process{
    int pid, at, bt;
    int ct, tat, wt, rt;
    int rem;
    bool started;
};

int main(){
    int n ;
    cout<<"Enter the total no of processes: ";
    cin>>n;
    vector<Process>p(n);
    for(int i = 0 ; i<n;i++){
        p[i].pid = i+1;
        cout<<"Enter the arrival time & burst time of Process "<<p[i].pid<<endl;
        cin>>p[i].at>> p[i].bt;
        p[i].rem = p[i].bt;
    }
    
    int tq;
    cout<<"Enter the Time Quantum: ";
    cin>>tq;

    int time = 0;
    int completed = 0;
    queue<int>q;
    vector<bool>inq(n,false);
    
    // push Processes arriving at 0 

    for(int i = 0;  i< n; i++){
        if(p[i].at == 0){
            q.push(i);
            inq[i] = true;
        }
    }

    while(completed< n){
    if(q.empty()) {  
            time++;
            for(int i = 0; i < n; i++) {
                if(!inq[i] && p[i].at <= time) {
                    q.push(i);
                    inq[i] = true;
                }
            }
            continue;
        }

    int idx = q.front();
    q.pop();

    // response time 
    if(!p[idx].started){
        p[idx].started = true;
        p[idx].rt = time - p[idx].at; 
    }

    int run = min(tq, p[idx].rem);
    p[idx].rem -= run;
    time += run;
    
    // add newly arrived processes 
    for(int i = 0; i<n; i++){
        if(!inq[i] && p[i].at <= time){
            q.push(i);
            inq[i] = true;
        }
    }

     // If process finished
        if(p[idx].rem == 0) {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt  = p[idx].tat - p[idx].bt;
            completed++;
        } else {
            q.push(idx);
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