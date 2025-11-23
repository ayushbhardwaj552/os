#include <iostream>
using namespace std;

int main() {
    int n, m; 
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resource types: ";
    cin >> m;

    int alloc[10][10], maxNeed[10][10], avail[10];
    int need[10][10];

    cout << "\nEnter Allocation Matrix:\n";
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            cin >> alloc[i][j];

    cout << "\nEnter Maximum Need Matrix:\n";
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            cin >> maxNeed[i][j];

    cout << "\nEnter Available Resources:\n";
    for(int j=0;j<m;j++)
        cin >> avail[j];

    // Calculate Need matrix
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++)
            need[i][j] = maxNeed[i][j] - alloc[i][j];

    int done[10] = {0};
    int safeSeq[10];
    int count = 0;

    while(count < n) {
        bool found = false;

        for(int i=0;i<n;i++) {
            if(!done[i]) {
                int j;
                for(j=0;j<m;j++) {
                    if(need[i][j] > avail[j])
                        break;
                }

                if(j == m) { 
                    for(int k=0;k<m;k++)
                        avail[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    done[i] = 1;
                    found = true;
                }
            }
        }

        if(!found) {
            cout << "\nSystem is NOT in safe state!";
            return 0;
        }
    }

    cout << "\nSystem is in SAFE STATE.\nSafe Sequence: ";
    for(int i=0;i<n;i++)
        cout << "P" << safeSeq[i] << " ";
    
    return 0;
}
