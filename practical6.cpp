#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void simulate(vector<int> pages, int capacity, int choice) {
    vector<int> frames;
    vector<int> lastUsed(capacity, -1);

    int pageFaults = 0, pageHits = 0;
    int fifoPointer = 0;

    cout << "\nPage\tFrames\t\tStatus\n";

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];
        bool found = false;

        // Check whether page is already present
        for (int j = 0; j < frames.size(); j++) {
            if (frames[j] == page) {
                found = true;
                lastUsed[j] = i;
                break;
            }
        }

        if (found) {
            pageHits++;
            cout << page << "\t";

            for (int x : frames)
                cout << x << " ";

            cout << "\t\tHit\n";
        }
        else {
            pageFaults++;

            // If a free frame is available
            if (frames.size() < capacity) {
                frames.push_back(page);
                lastUsed[frames.size() - 1] = i;
            }
            else {
                int victim = 0;

                if (choice == 1) {
                    // FIFO
                    victim = fifoPointer;
                    fifoPointer = (fifoPointer + 1) % capacity;
                }
                else if (choice == 2) {
                    // LRU
                    for (int j = 1; j < capacity; j++) {
                        if (lastUsed[j] < lastUsed[victim])
                            victim = j;
                    }
                }
                else if (choice == 3) {
                    // Optimal
                    int farthest = -1;

                    for (int j = 0; j < capacity; j++) {
                        int nextUse = pages.size() + 1;

                        for (int k = i + 1; k < pages.size(); k++) {
                            if (pages[k] == frames[j]) {
                                nextUse = k;
                                break;
                            }
                        }

                        if (nextUse > farthest) {
                            farthest = nextUse;
                            victim = j;
                        }
                    }
                }

                frames[victim] = page;
                lastUsed[victim] = i;
            }

            cout << page << "\t";

            for (int x : frames)
                cout << x << " ";

            cout << "\t\tPage Fault\n";
        }
    }

    cout << "\nTotal Page Faults = " << pageFaults;
    cout << "\nTotal Page Hits = " << pageHits << endl;
}

int main() {
    int n, capacity, choice;

    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);

    cout << "Enter page reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> capacity;

    if (n <= 0 || capacity <= 0) {
        cout << "Invalid input!";
        return 0;
    }

    cout << "\n1. FIFO";
    cout << "\n2. LRU";
    cout << "\n3. Optimal";
    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice < 1 || choice > 3) {
        cout << "Invalid choice!";
        return 0;
    }

    simulate(pages, capacity, choice);
    return 0;
}
