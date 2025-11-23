// FIFO
#include <iostream>
#include <queue>
using namespace std;

int main() {
    int n, f;
    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];
    cout << "Enter page reference string:\n";
    for(int i=0;i<n;i++) cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    queue<int> q;
    int faults = 0;

    cout << "\nFIFO Page Replacement\n";

    for(int i=0; i<n; i++) {
        bool found = false;
        queue<int> temp = q;

        while(!temp.empty()) {
            if(temp.front() == pages[i]) {
                found = true;
                break;
            }
            temp.pop();
        }

        if(!found) {
            faults++;
            if(q.size() == f) q.pop();
            q.push(pages[i]);
        }

        cout << "After page " << pages[i] << ": ";
        temp = q;
        while(!temp.empty()) {
            cout << temp.front() << " ";
            temp.pop();
        }
        cout << endl;
    }

    cout << "\nTotal Page Faults = " << faults << endl;
}
