#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <semaphore.h>
#include <queue>
#include <chrono>

using namespace std;

queue<int> buffer;
const int BUFFER_SIZE = 3;

mutex mtx;
condition_variable cv;
sem_t emptySlots;

bool finished = false;

void producer() {
    for (int i = 1; i <= 5; i++) {
        sem_wait(&emptySlots);

        {
            lock_guard<mutex> lock(mtx);

            buffer.push(i);
            cout << "Producer produced: " << i << endl;
        }

        cv.notify_one();
        this_thread::sleep_for(chrono::milliseconds(500));
    }

    {
        lock_guard<mutex> lock(mtx);
        finished = true;
    }

    cv.notify_all();
}

void consumer() {
    while (true) {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, [] {
            return !buffer.empty() || finished;
        });

        if (buffer.empty() && finished) {
            break;
        }

        int item = buffer.front();
        buffer.pop();

        cout << "Consumer consumed: " << item << endl;

        lock.unlock();
        sem_post(&emptySlots);

        this_thread::sleep_for(chrono::milliseconds(700));
    }
}

int main() {
    sem_init(&emptySlots, 0, BUFFER_SIZE);

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    sem_destroy(&emptySlots);

    cout << "Synchronization completed." << endl;

    return 0;
}