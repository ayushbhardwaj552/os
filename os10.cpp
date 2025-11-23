// LR U 
#include <iostream>
#include <vector>
#include <algorithm>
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

    vector<int> frames;
    int faults = 0;

    cout << "\nLRU Page Replacement\n";

    for(int i=0; i<n; i++) {
        auto it = find(frames.begin(), frames.end(), pages[i]);

        // Page NOT found
        if(it == frames.end()) {
            faults++;
            if(frames.size() == f)
                frames.erase(frames.begin()); // remove LRU
            frames.push_back(pages[i]);
        }
        else {
            // Page found → move to end (most recently used)
            frames.erase(it);
            frames.push_back(pages[i]);
        }

        cout << "After page " << pages[i] << ": ";
        for(int x : frames) cout << x << " ";
        cout << endl;
    }

    cout << "\nTotal Page Faults = " << faults << endl;
}
