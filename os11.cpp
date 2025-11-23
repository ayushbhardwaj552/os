// LFU 

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Page {
    int number;
    int freq;
    int age;
};

int main() {
    int n, f;
    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];
    cout << "Enter page reference string:\n";
    for(int i=0;i<n;i++) cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> f;

    vector<Page> frames;
    int faults = 0;
    int timer = 0;

    cout << "\nLFU Page Replacement\n";

    for(int i=0; i<n; i++) {
        timer++;
        bool found = false;

        for(auto &p : frames) {
            if(p.number == pages[i]) {
                p.freq++;
                p.age = timer;
                found = true;
                break;
            }
        }

        if(!found) {
            faults++;
            if(frames.size() == f) {
                // Find least frequently used
                auto victim = min_element(frames.begin(), frames.end(),
                    [](const Page &a, const Page &b){
                        if(a.freq == b.freq)
                            return a.age < b.age; // remove oldest on tie
                        return a.freq < b.freq;
                    });
                frames.erase(victim);
            }
            frames.push_back({pages[i], 1, timer});
        }

        cout << "After page " << pages[i] << ": ";
        for(auto p : frames) cout << p.number << " ";
        cout << endl;
    }

    cout << "\nTotal Page Faults = " << faults << endl;
}
