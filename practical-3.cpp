#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Process {
public:
    int id, at, bt, ct, tat, wt;
};

void display(vector<Process> p) {
    float avgWT = 0, avgTAT = 0;

    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < p.size(); i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        avgWT += p[i].wt;
        avgTAT += p[i].tat;

        cout << "P" << p[i].id << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;
    }

    cout << "\nAverage Waiting Time: "
         << avgWT / p.size();

    cout << "\nAverage Turnaround Time: "
         << avgTAT / p.size() << endl;
}

// FCFS Scheduling
void FCFS(vector<Process> p) {
    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.at < b.at;
    });

    int time = 0;

    for(int i = 0; i < p.size(); i++) {
        if(time < p[i].at)
            time = p[i].at;

        time += p[i].bt;
        p[i].ct = time;
    }

    cout << "\nFCFS Scheduling";
    display(p);
}

// SJF Scheduling (Non-preemptive)
void SJF(vector<Process> p) {
    int n = p.size();
    int time = 0, completed = 0;
    vector<bool> done(n, false);

    while(completed < n) {
        int index = -1;
        int shortest = 999999;

        for(int i = 0; i < n; i++) {
            if(!done[i] && p[i].at <= time &&
               p[i].bt < shortest) {
                shortest = p[i].bt;
                index = i;
            }
        }

        if(index == -1) {
            time++;
            continue;
        }

        time += p[index].bt;
        p[index].ct = time;

        done[index] = true;
        completed++;
    }

    cout << "\nSJF Scheduling";
    display(p);
}

// Round Robin Scheduling
void RR(vector<Process> p, int quantum) {
    int n = p.size();
    vector<int> rem(n);

    for(int i = 0; i < n; i++)
        rem[i] = p[i].bt;

    vector<int> order(n);
    for(int i = 0; i < n; i++)
        order[i] = i;

    sort(order.begin(), order.end(), [&](int a, int b) {
        return p[a].at < p[b].at;
    });

    queue<int> q;
    int time = 0, completed = 0, next = 0;

    while(completed < n) {

        if(q.empty() && next < n && time < p[order[next]].at)
            time = p[order[next]].at;

        while(next < n && p[order[next]].at <= time) {
            q.push(order[next]);
            next++;
        }

        int i = q.front();
        q.pop();

        int run = min(quantum, rem[i]);

        time += run;
        rem[i] -= run;

        while(next < n && p[order[next]].at <= time) {
            q.push(order[next]);
            next++;
        }

        if(rem[i] > 0) {
            q.push(i);
        }
        else {
            p[i].ct = time;
            completed++;
        }
    }

    cout << "\nRound Robin Scheduling";
    display(p);
}

int main() {
    int n, choice, quantum;

    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for(int i = 0; i < n; i++) {
        p[i].id = i + 1;

        cout << "\nEnter Arrival Time of P" << i + 1 << ": ";
        cin >> p[i].at;

        cout << "Enter Burst Time of P" << i + 1 << ": ";
        cin >> p[i].bt;
    }

    cout << "\n1. FCFS";
    cout << "\n2. SJF";
    cout << "\n3. Round Robin";

    cout << "\nEnter your choice: ";
    cin >> choice;

    switch(choice) {
        case 1:
            FCFS(p);
            break;

        case 2:
            SJF(p);
            break;

        case 3:
            cout << "Enter Time Quantum: ";
            cin >> quantum;

            if(quantum <= 0) {
                cout << "Invalid Time Quantum";
                return 0;
            }

            RR(p, quantum);
            break;

        default:
            cout << "Invalid Choice";
    }

    return 0;
}
