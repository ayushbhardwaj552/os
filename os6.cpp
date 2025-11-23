#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

int binarySemaphore = 1;   // 1 = available, 0 = locked

void waitBinary(int &s) {
    while (s <= 0);  // busy wait
    s = 0;
}

void signalBinary(int &s) {
    s = 1;
}

void process(int id) {
    cout << "Process " << id << " is waiting...\n";

    waitBinary(binarySemaphore);
    cout << "Process " << id << " entered critical section\n";

    this_thread::sleep_for(chrono::seconds(1));

    cout << "Process " << id << " exiting critical section\n";
    signalBinary(binarySemaphore);
}

int main() {
    thread t1(process, 1);
    thread t2(process, 2);
    thread t3(process, 3);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}
