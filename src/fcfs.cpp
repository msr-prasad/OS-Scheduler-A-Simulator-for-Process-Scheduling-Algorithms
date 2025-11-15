#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid, arrivalTime, burstTime;
    int waitingTime, turnaroundTime, completionTime;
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

    // Sort by arrival time
    sort(procs.begin(), procs.end(), [](Process &a, Process &b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    for (int i = 0; i < n; i++) {
        if (currentTime < procs[i].arrivalTime)
            currentTime = procs[i].arrivalTime;
        procs[i].completionTime = currentTime + procs[i].burstTime;
        procs[i].turnaroundTime = procs[i].completionTime - procs[i].arrivalTime;
        procs[i].waitingTime = procs[i].turnaroundTime - procs[i].burstTime;
        currentTime = procs[i].completionTime;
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
