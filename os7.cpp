// Counting semaphore 
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

int countSemaphore = 2;   // allow 2 processes at a time

void waitCount(int &s) {
    while (s <= 0); // busy wait
    s--;
}

void signalCount(int &s) {
    s++;
}

void process(int id) {
    cout << "Process " << id << " is waiting...\n";

    waitCount(countSemaphore);
    cout << "Process " << id << " entered critical section\n";

    this_thread::sleep_for(chrono::seconds(1));

    cout << "Process " << id << " exiting critical section\n";
    signalCount(countSemaphore);
}

int main() {
    thread t1(process, 1);
    thread t2(process, 2);
    thread t3(process, 3);
    thread t4(process, 4);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    return 0;
}
