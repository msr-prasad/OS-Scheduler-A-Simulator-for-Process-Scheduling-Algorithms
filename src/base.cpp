#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;             // Process ID
    int arrivalTime;     // Arrival time
    int burstTime;       // CPU burst time
    int waitingTime;     // Waiting time
    int turnaroundTime;  // Turnaround time
    int completionTime;  // Completion time
};

// Utility function to print results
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
