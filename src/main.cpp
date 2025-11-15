#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <climits>
#include <cstdlib>
#include <fstream>
#include <string>
using namespace std;

// Process structure
struct Process {
    int pid, arrivalTime, burstTime, priority;
    int waitingTime, turnaroundTime, completionTime;
    int remainingTime; // For preemptive algorithms
};

struct GanttSegment {
    int pid;   // 0 means IDLE
    int start;
    int end;
};

// Function declarations
void fcfs();
void sjfNonPreemptive();
void sjfPreemptive();
void roundRobin();
void priorityScheduling();
void printResults(vector<Process> &procs);
void clearScreen();
void waitForEnter();
void printGantt(const vector<GanttSegment> &timeline);
void appendGanttCSV(const string &algoName, const vector<GanttSegment> &timeline, const string &path = "src/scheduler.log");
static void addTimelineSegment(vector<GanttSegment> &timeline, int pid, int start, int end) {
    if (start >= end) return;
    if (!timeline.empty()) {
        GanttSegment &last = const_cast<GanttSegment&>(timeline.back());
        if (last.pid == pid && last.end == start) {
            last.end = end;
            return;
        }
    }
    timeline.push_back({pid, start, end});
}

int main() {
    int choice;
    while (true) {
        clearScreen();
        cout << "\n====== CPU Scheduling Simulator ======\n";
        cout << "1. First Come First Serve (FCFS)\n";
        cout << "2. Shortest Job First (Non-preemptive)\n";
        cout << "3. Shortest Job First (Preemptive / SRTF)\n";
        cout << "4. Round Robin (RR)\n";
        cout << "5. Priority Scheduling\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            waitForEnter();
            continue;
        }

        switch (choice) {
            case 1: 
                fcfs(); 
                break;
            case 2: 
                sjfNonPreemptive(); 
                break;
            case 3: 
                sjfPreemptive(); 
                break;
            case 4: 
                roundRobin(); 
                break;
            case 5: 
                priorityScheduling(); 
                break;
            case 6: 
                cout << "Exiting...\n"; 
                return 0;
            default: 
                cout << "Invalid choice! Please enter 1-6.\n"; 
                waitForEnter();
                break;
        }
    }
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void waitForEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printResults(vector<Process> &procs) {
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    cout << "----------------------------------------\n";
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

    cout << "\nAverage Waiting Time: " << fixed << setprecision(2) << avgWT / procs.size();
    cout << "\nAverage Turnaround Time: " << avgTAT / procs.size() << endl;
}

void fcfs() {
    clearScreen();
    cout << "\n=== First Come First Serve (FCFS) ===\n\n";
    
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
    vector<GanttSegment> timeline;
    for (int i = 0; i < n; i++) {
        if (currentTime < procs[i].arrivalTime) {
            addTimelineSegment(timeline, 0, currentTime, procs[i].arrivalTime);
            currentTime = procs[i].arrivalTime;
        }
        addTimelineSegment(timeline, procs[i].pid, currentTime, currentTime + procs[i].burstTime);
        procs[i].completionTime = currentTime + procs[i].burstTime;
        procs[i].turnaroundTime = procs[i].completionTime - procs[i].arrivalTime;
        procs[i].waitingTime = procs[i].turnaroundTime - procs[i].burstTime;
        currentTime = procs[i].completionTime;
    }

    printResults(procs);
    printGantt(timeline);
    appendGanttCSV("FCFS", timeline);
    waitForEnter();
}

void sjfNonPreemptive() {
    clearScreen();
    cout << "\n=== Shortest Job First (Non-preemptive) ===\n\n";
    
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for Process " << i + 1 << ": ";
        cin >> procs[i].arrivalTime >> procs[i].burstTime;
    }

    int currentTime = 0;
    int completed = 0;
    vector<GanttSegment> timeline;
    vector<bool> done(n, false);

    while (completed < n) {
        int shortest = -1;
        int minBurst = INT_MAX;
        
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrivalTime <= currentTime && procs[i].burstTime < minBurst) {
                shortest = i;
                minBurst = procs[i].burstTime;
            }
        }
        
        if (shortest == -1) {
            addTimelineSegment(timeline, 0, currentTime, currentTime + 1);
            currentTime++;
            continue;
        }
        if (currentTime < procs[shortest].arrivalTime) {
            addTimelineSegment(timeline, 0, currentTime, procs[shortest].arrivalTime);
            currentTime = procs[shortest].arrivalTime;
        }
        addTimelineSegment(timeline, procs[shortest].pid, currentTime, currentTime + procs[shortest].burstTime);
        procs[shortest].completionTime = currentTime + procs[shortest].burstTime;
        procs[shortest].turnaroundTime = procs[shortest].completionTime - procs[shortest].arrivalTime;
        procs[shortest].waitingTime = procs[shortest].turnaroundTime - procs[shortest].burstTime;
        
        currentTime = procs[shortest].completionTime;
        done[shortest] = true;
        completed++;
    }

    printResults(procs);
    printGantt(timeline);
    appendGanttCSV("SJF_NP", timeline);
    waitForEnter();
}

void sjfPreemptive() {
    clearScreen();
    cout << "\n=== Shortest Job First (Preemptive / SRTF) ===\n\n";
    
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for Process " << i + 1 << ": ";
        cin >> procs[i].arrivalTime >> procs[i].burstTime;
        procs[i].remainingTime = procs[i].burstTime;
    }

    int currentTime = 0;
    int completed = 0;
    vector<GanttSegment> timeline;
    int lastPid = -2; // track context switches; -2 means none yet
    int segmentStart = 0;
    vector<bool> done(n, false);

    while (completed < n) {
        int shortest = -1;
        int minBurst = INT_MAX;
        
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrivalTime <= currentTime && procs[i].remainingTime < minBurst && procs[i].remainingTime > 0) {
                shortest = i;
                minBurst = procs[i].remainingTime;
            }
        }
        
        int runningPid = 0;
        if (shortest == -1) {
            runningPid = 0; // idle
        } else {
            runningPid = procs[shortest].pid;
            procs[shortest].remainingTime--;
        }
        // open or switch segment
        if (lastPid != runningPid) {
            if (lastPid != -2) {
                addTimelineSegment(timeline, lastPid, segmentStart, currentTime);
            }
            segmentStart = currentTime;
            lastPid = runningPid;
        }
        currentTime++;
        
        if (shortest != -1 && procs[shortest].remainingTime == 0) {
            procs[shortest].completionTime = currentTime;
            procs[shortest].turnaroundTime = procs[shortest].completionTime - procs[shortest].arrivalTime;
            procs[shortest].waitingTime = procs[shortest].turnaroundTime - procs[shortest].burstTime;
            done[shortest] = true;
            completed++;
        }
    }
    // close last open segment
    if (lastPid != -2) {
        addTimelineSegment(timeline, lastPid, segmentStart, currentTime);
    }

    printResults(procs);
    printGantt(timeline);
    appendGanttCSV("SJF_P", timeline);
    waitForEnter();
}

void roundRobin() {
    clearScreen();
    cout << "\n=== Round Robin (RR) ===\n\n";
    
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> quantum;

    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for Process " << i + 1 << ": ";
        cin >> procs[i].arrivalTime >> procs[i].burstTime;
        procs[i].remainingTime = procs[i].burstTime;
    }

    int currentTime = 0;
    int completed = 0;
    vector<GanttSegment> timeline;
    vector<bool> done(n, false);

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrivalTime <= currentTime && procs[i].remainingTime > 0) {
                int executeTime = min(quantum, procs[i].remainingTime);
                addTimelineSegment(timeline, procs[i].pid, currentTime, currentTime + executeTime);
                procs[i].remainingTime -= executeTime;
                currentTime += executeTime;
                
                if (procs[i].remainingTime == 0) {
                    procs[i].completionTime = currentTime;
                    procs[i].turnaroundTime = procs[i].completionTime - procs[i].arrivalTime;
                    procs[i].waitingTime = procs[i].turnaroundTime - procs[i].burstTime;
                    done[i] = true;
                    completed++;
                }
            }
        }
        
        // Check if all processes are done or waiting
        bool allWaiting = true;
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrivalTime <= currentTime) {
                allWaiting = false;
                break;
            }
        }
        
        if (allWaiting) {
            addTimelineSegment(timeline, 0, currentTime, currentTime + 1);
            currentTime++;
        }
    }

    printResults(procs);
    printGantt(timeline);
    appendGanttCSV("RR", timeline);
    waitForEnter();
}

void priorityScheduling() {
    clearScreen();
    cout << "\n=== Priority Scheduling ===\n\n";
    
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> procs(n);
    for (int i = 0; i < n; i++) {
        procs[i].pid = i + 1;
        cout << "Enter Arrival Time, Burst Time, and Priority for Process " << i + 1 << ": ";
        cin >> procs[i].arrivalTime >> procs[i].burstTime >> procs[i].priority;
        // Lower priority number means higher priority
    }

    int currentTime = 0;
    int completed = 0;
    vector<GanttSegment> timeline;
    vector<bool> done(n, false);

    while (completed < n) {
        int highest = -1;
        int minPriority = INT_MAX;
        
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].arrivalTime <= currentTime && procs[i].priority < minPriority) {
                highest = i;
                minPriority = procs[i].priority;
            }
        }
        
        if (highest == -1) {
            addTimelineSegment(timeline, 0, currentTime, currentTime + 1);
            currentTime++;
            continue;
        }
        if (currentTime < procs[highest].arrivalTime) {
            addTimelineSegment(timeline, 0, currentTime, procs[highest].arrivalTime);
            currentTime = procs[highest].arrivalTime;
        }
        addTimelineSegment(timeline, procs[highest].pid, currentTime, currentTime + procs[highest].burstTime);
        procs[highest].completionTime = currentTime + procs[highest].burstTime;
        procs[highest].turnaroundTime = procs[highest].completionTime - procs[highest].arrivalTime;
        procs[highest].waitingTime = procs[highest].turnaroundTime - procs[highest].burstTime;
        
        currentTime = procs[highest].completionTime;
        done[highest] = true;
        completed++;
    }

    printResults(procs);
    printGantt(timeline);
    appendGanttCSV("PRIORITY", timeline);
    waitForEnter();
}

void printGantt(const vector<GanttSegment> &timeline) {
    if (timeline.empty()) return;
    cout << "\nGantt Chart (time):\n";
    // Top bar with segments
    cout << "|";
    for (const auto &seg : timeline) {
        int width = max(1, seg.end - seg.start);
        string label = seg.pid == 0 ? string("IDLE") : (string("P") + to_string(seg.pid));
        if ((int)label.size() > width) label = label.substr(0, width);
        int leftPad = (width - (int)label.size()) / 2;
        int rightPad = width - (int)label.size() - leftPad;
        cout << string(leftPad, '-') << label << string(rightPad, '-') << "|";
    }
    cout << "\n";
    // Time scale beneath
    int lastTime = timeline.front().start;
    cout << lastTime;
    for (const auto &seg : timeline) {
        int spaces = max(1, seg.end - seg.start);
        cout << string(spaces, ' ') << seg.end;
        lastTime = seg.end;
    }
    cout << "\n";
}

void appendGanttCSV(const string &algoName, const vector<GanttSegment> &timeline, const string &path) {
    ofstream out(path, ios::app);
    if (!out) return;
    out << "ALGORITHM,PID,START,END\n";
    for (const auto &seg : timeline) {
        out << algoName << "," << (seg.pid) << "," << seg.start << "," << seg.end << "\n";
    }
}
