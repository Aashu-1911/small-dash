#include <iostream>
using namespace std;

struct Process {
    int id, at, bt, rt, priority;
    int ct, tat, wt;
    bool done;
};

void calculate(Process p[], int n, int choice) {
    int time = 0, completed = 0;

    // Reset values
    for (int i = 0; i < n; i++) {
        p[i].rt = p[i].bt;
        p[i].done = false;
    }

    while (completed < n) {
        int index = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && !p[i].done) {

                if (index == -1)
                    index = i;

                // SRTF
                if (choice == 1 && p[i].rt < p[index].rt)
                    index = i;

                // Priority
                if ((choice == 2 || choice == 3) &&
                    p[i].priority < p[index].priority)
                    index = i;
            }
        }

        // No process has arrived
        if (index == -1) {
            time++;
            continue;
        }

        // Preemptive scheduling
        if (choice == 1 || choice == 2) {
            p[index].rt--;
            time++;

            if (p[index].rt == 0) {
                p[index].ct = time;
                p[index].tat = p[index].ct - p[index].at;
                p[index].wt = p[index].tat - p[index].bt;
                p[index].done = true;
                completed++;
            }
        }

        // Non-preemptive priority
        else {
            time += p[index].bt;

            p[index].ct = time;
            p[index].tat = p[index].ct - p[index].at;
            p[index].wt = p[index].tat - p[index].bt;
            p[index].done = true;

            completed++;
        }
    }

    cout << "\nID\tAT\tBT";

    if (choice != 1)
        cout << "\tPri";

    cout << "\tCT\tTAT\tWT\n";

    float totalWT = 0, totalTAT = 0;

    for (int i = 0; i < n; i++) {
        cout << p[i].id << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t";

        if (choice != 1)
            cout << p[i].priority << "\t";

        cout << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << "\n";

        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }

    cout << "\nAverage Waiting Time = " << totalWT / n;
    cout << "\nAverage Turnaround Time = " << totalTAT / n << endl;
}

int main() {
    int n, choice;

    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;

        cout << "\nProcess " << i + 1 << endl;

        cout << "Arrival Time: ";
        cin >> p[i].at;

        cout << "Burst Time: ";
        cin >> p[i].bt;

        cout << "Priority: ";
        cin >> p[i].priority;
    }

    cout << "\n1. SRTF";
    cout << "\n2. Priority Preemptive";
    cout << "\n3. Priority Non-Preemptive";
    cout << "\nEnter choice: ";
    cin >> choice;

    calculate(p, n, choice);

    return 0;
}