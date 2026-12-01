#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <semaphore>
#include <queue>
#include <chrono>

using namespace std;

queue<int> buffer;
const int BUFFER_SIZE = 5;

// Synchronization variables
counting_semaphore<5> emptySlots(BUFFER_SIZE);
counting_semaphore<5> full(0);

mutex mtx;

// Condition variable
mutex cv_mtx;
condition_variable cv;
bool ready = false;

// Producer function
void producer() {
    for (int i = 1; i <= 5; i++) {
        emptySlots.acquire();

        mtx.lock();

        buffer.push(i);
        cout << "Producer produced: " << i << endl;

        mtx.unlock();
        full.release();
        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

// Consumer function
void consumer() {
    for (int i = 1; i <= 5; i++) {
        full.acquire();

        mtx.lock();
        int item = buffer.front();
        buffer.pop();

        cout << "Consumer consumed: " << item << endl;

        mtx.unlock();
        emptySlots.release();

        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

// Condition variable demonstration
void waitingThread() {
    unique_lock<mutex> lock(cv_mtx);

    cout << "\nThread is waiting for signal..." << endl;

    cv.wait(lock, [] {
        return ready;
    });

    cout << "Thread received signal and resumed!" << endl;
}

int main() {
    cout << "===== PRODUCER CONSUMER PROBLEM =====" << endl;

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    cout << "\n===== CONDITION VARIABLE DEMO =====" << endl;

    thread t3(waitingThread);

    this_thread::sleep_for(chrono::seconds(1));
	{
        lock_guard<mutex> lock(cv_mtx);
        ready = true;
    }

    cv.notify_one();

    t3.join();

    cout << "\nProgram completed successfully!" << endl;

    return 0;
}