#include <iostream>
#include <vector>
using namespace std;

int n, m;

bool isSafe(vector<vector<int>> &allocation, vector<vector<int>> &need, vector<int> available) {
    vector<int> work = available;
    vector<bool> finish(n, false);
    vector<int> safeSequence;

    int count = 0;

    while (count < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {
            if (finish[i] == false) {
                int j;

                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j])
                        break;
                }

                if (j == m) {
                    for (int k = 0; k < m; k++) {
                        work[k] += allocation[i][k];
                    }

                    safeSequence.push_back(i);
                    finish[i] = true;
                    count++;
                    found = true;
                }
            }
        }

        if (found == false) {
            cout << "\nSystem is in an unsafe state.\n";
            return false;
        }
    }

    cout << "\nSystem is in a safe state.\n";
    cout << "Safe Sequence: ";

    for (int i = 0; i < n; i++) {
        cout << "P" << safeSequence[i];
        if (i != n - 1) cout << " -> ";
    }

    cout << endl;
    return true;
}

int main() {
    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> maximum(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));

    vector<int> available(m);
    cout << "\nEnter Allocation Matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];
        }
    }

    cout << "\nEnter Maximum Matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> maximum[i][j];
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    cout << "\nEnter Available Resources:\n";

    for (int j = 0; j < m; j++) {
        cin >> available[j];
    }

    cout << "\nNeed Matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << need[i][j] << " ";
        }

        cout << endl;
    }

    cout << "\nInitial System Status:";

    if (!isSafe(allocation, need, available)) {
        return 0;
    }

    int choice, resource, amount;

    do {
        cout << "\n----- MENU -----\n";
        cout << "1. Increase Available Resources\n";
        cout << "2. Decrease Available Resources\n";
        cout << "3. Display Available Resources\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
            case 2: {
                cout << "Enter resource index (0 to " << m - 1 << "): ";
                cin >> resource;

                cout << "Enter amount: ";
                cin >> amount;

                if (resource < 0 || resource >= m || amount <= 0) {
                    cout << "Invalid input!\n";
                    break;
                }

                vector<int> temp = available;

                if (choice == 1) {
                    temp[resource] += amount;
                }
                else {
                    if (amount > available[resource]) {
                        cout << "Insufficient available resources!\n";
                        break;
                    }

                    temp[resource] -= amount;
                }

                if (isSafe(allocation, need, temp)) {
                    available = temp;

                    cout << "Resource modification successful.\n";
                }
                else {
                    cout << "Modification rejected.\n";
                    cout << "Original resources retained.\n";
                }

                break;
            }

            case 3: {
                cout << "Available Resources: ";

                for (int j = 0; j < m; j++) {
                    cout << available[j] << " ";
                }

                cout << endl;
                break;
            }

            case 4:
                cout << "Program terminated.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}