#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Job {
public:
    int pid;
    double arrivalTime;
    double burstTime;
    double remaining_burst;
    int priority;


    double start_time = -1;
    double completiontime = 0;
    double tat = 0;
    double waitingTime = 0;
    bool isComplete = false;
};

//function to print results
void printResults(vector<Job>& jobs, string algoName) {
    cout << "\n=== " << algoName << " ===\n";
    cout << "PID\tArrival\tBurst\tPriority\tStart\tCompletion\tTAT\tWaiting\n";
    double totalTAT = 0;
    for (auto& job : jobs) {
        job.waitingTime = job.tat - job.burstTime;
        cout << job.pid << "\t"
            << job.arrivalTime << "\t"
            << job.burstTime << "\t"
            << job.priority << "\t\t"
            << job.start_time << "\t"
            << job.completiontime << "\t\t"
            << job.tat << "\t"
            << job.waitingTime << "\n";
        totalTAT += job.tat;
    }
    cout << "Average TAT: " << totalTAT / jobs.size() << "\n";
}

//first come first serve (Non-preemptive)
void FCFS(vector<Job> jobs) {
    double time = 0;


    for (auto& job : jobs) {
        if (time < job.arrivalTime)
            time = job.arrivalTime;


        job.start_time = time;
        time += job.burstTime;
        job.completiontime = time;
        job.tat = job.completiontime - job.arrivalTime;
    }
    printResults(jobs, "FCFS");
}

//shortest job next (Non-preemptive)
void SJN(vector<Job> jobs) {
    double time = 0;
    int completed = 0;
    int n = jobs.size();

    while (completed < n) {
        double minBurst = 1e9;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!jobs[i].isComplete && jobs[i].arrivalTime <= time && jobs[i].burstTime < minBurst) {
                minBurst = jobs[i].burstTime;
                idx = i;
            }
        }
        if (idx == -1) {
            time++;
            continue;
        }
        Job& job = jobs[idx];
        job.start_time = time;
        time += job.burstTime;
        job.completiontime = time;
        job.tat = job.completiontime - job.arrivalTime;
        job.isComplete = true;
        completed++;
    }
    printResults(jobs, "SJN");
}

//priority Preemptive
void PriorityPreemptive(vector<Job> jobs) {
    double time = 0;
    int completed = 0;
    int n = jobs.size();

    while (completed < n) {
        int idx = -1;
        int highestPriority = 1e9; //smaller number = higher priority
        for (int i = 0; i < n; i++) {
            if (!jobs[i].isComplete && jobs[i].arrivalTime <= time && jobs[i].priority < highestPriority) {
                highestPriority = jobs[i].priority;
                idx = i;
            }
        }
        if (idx == -1) {
            time++;
            continue;
        }
        Job& job = jobs[idx];

        if (job.start_time == -1) job.start_time = time;
        job.remaining_burst -= 1;
        time += 1;
        if (job.remaining_burst <= 0) {
            job.completiontime = time;
            job.tat = job.completiontime - job.arrivalTime;
            job.isComplete = true;
            completed++;
        }
    }
    printResults(jobs, "Priority Preemptive");
}

//round Robin
void RoundRobin(vector<Job>& jobs) {
    int systemtime = 0;
    double local_quantum;
    int system_qt = 2;
    int completed_jobs = 0;
    int numJob = jobs.size();

    while (completed_jobs < numJob) {
        for (int i = 0; i < numJob; i++) {
            if (jobs[i].arrivalTime <= systemtime && jobs[i].isComplete == false) {
                local_quantum = system_qt + jobs[i].priority / 2.0;


                if (jobs[i].start_time ==-1)
                    jobs[i].start_time = systemtime;


                if (local_quantum > jobs[i].remaining_burst) {
                    jobs[i].completiontime = systemtime + jobs[i].remaining_burst;
                    systemtime += jobs[i].remaining_burst;
                    jobs[i].tat = jobs[i].completiontime - jobs[i].arrivalTime;
                    jobs[i].isComplete = true;
                    completed_jobs += 1;
                }
                else {
                    jobs[i].completiontime = systemtime + local_quantum;
                    systemtime += local_quantum;
                    jobs[i].remaining_burst -= local_quantum;
                }
            }
        }
        systemtime += 1;
    }

    printResults(jobs, "Round Robin");
}

int main() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;




    vector<Job> jobs(n);
    for (int i = 0; i < n; i++) {
        jobs[i].pid = i + 1;
        cout << "Enter Arrival Time, Burst Time, Priority for Job " << i + 1 << ": ";
        cin >> jobs[i].arrivalTime >> jobs[i].burstTime >> jobs[i].priority;
        jobs[i].remaining_burst = jobs[i].burstTime;
    }




    //reset jobs between algorithms
    auto resetJobs = [&jobs]() {
        for (auto& job : jobs) {
            job.start_time = -1;
            job.completiontime = 0;
            job.tat = 0;
            job.isComplete = false;
            job.remaining_burst = job.burstTime;
        }
        };

    //runs all algorithms
    FCFS(jobs);
    resetJobs();
    SJN(jobs);
    resetJobs();
    PriorityPreemptive(jobs);
    resetJobs();
    RoundRobin(jobs);

    return 0;
}





