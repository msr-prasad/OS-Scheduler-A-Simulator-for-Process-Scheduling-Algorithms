#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Process {
    int pid, arrivalTime, burstTime;
    int waitingTime = 0, turnaroundTime = 0, completionTime = 0;
    int remainingTime;
};

void printResults(vector<Process> &procs);

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for Process " << i + 1 << ": ";
        cin >> procs[i].arrivalTime >> procs[i].burstTime;
        procs[i].remainingTime = procs[i].burstTime;
    }

    cout << "Enter Time Quantum: ";
    cin >> quantum;

    queue<int> q;
    int currentTime = 0, completed = 0;
    vector<bool> inQueue(n, false);

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (procs[i].arrivalTime <= currentTime && !inQueue[i] && procs[i].remainingTime > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (q.empty()) {
            currentTime++;
            continue;
        }

        int idx = q.front();
        q.pop();
        inQueue[idx] = false;

        int execTime = min(quantum, procs[idx].remainingTime);
        procs[idx].remainingTime -= execTime;
        currentTime += execTime;

        for (int i = 0; i < n; i++) {
            if (procs[i].arrivalTime <= currentTime && !inQueue[i] && procs[i].remainingTime > 0) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (procs[idx].remainingTime > 0) {
            q.push(idx);
            inQueue[idx] = true;
        } else {
            completed++;
            procs[idx].completionTime = currentTime;
            procs[idx].turnaroundTime = procs[idx].completionTime - procs[idx].arrivalTime;
            procs[idx].waitingTime = procs[idx].turnaroundTime - procs[idx].burstTime;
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
