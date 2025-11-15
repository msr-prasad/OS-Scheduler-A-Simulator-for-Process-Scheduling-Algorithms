#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Process {
    int pid, arrivalTime, burstTime;
    int waitingTime, turnaroundTime, completionTime;
    bool completed = false;
};

void printResults(vector<Process> &procs);

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for Process " << i + 1 << ": ";
        cin >> procs[i].arrivalTime >> procs[i].burstTime;
    }

    int completed = 0, currentTime = 0;
    while (completed < n) {
        int idx = -1, minBT = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!procs[i].completed && procs[i].arrivalTime <= currentTime) {
                if (procs[i].burstTime < minBT) {
                    minBT = procs[i].burstTime;
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            currentTime += procs[idx].burstTime;
            procs[idx].completionTime = currentTime;
            procs[idx].turnaroundTime = procs[idx].completionTime - procs[idx].arrivalTime;
            procs[idx].waitingTime = procs[idx].turnaroundTime - procs[idx].burstTime;
            procs[idx].completed = true;
            completed++;
        } else {
            currentTime++;
        }
    }

    printResults(procs);
}

void printResults(vector<Process> &procs) {
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (auto &p : procs) {
        cout << p.pid << "\t" 
             << p.arrivalTime << "\t" 
             << p.burstTime << "\t" 
             << p.completionTime << "\t" 
             << p.turnaroundTime << "\t" 
             << p.waitingTime << "\n";
    }

    double avgWT = 0, avgTAT = 0;
    for (auto &p : procs) {
        avgWT += p.waitingTime;
        avgTAT += p.turnaroundTime;
    }

    cout << "\nAverage Waiting Time: " << avgWT / procs.size();
    cout << "\nAverage Turnaround Time: " << avgTAT / procs.size() << endl;
}
