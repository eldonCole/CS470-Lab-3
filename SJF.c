#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int waiting_time;
    int turnaround_time;
    int is_completed;
} Process;

int n; // Number of processes

// Function to find the index of the process with the shortest remaining time
int findNextProcess(Process proc[], int current_time) {
    int idx = -1;
    int min_remaining = INT_MAX; // start with a very large value

    for (int i = 0; i < n; i++) {
        // candidate if: has arrived, not completed, and still has remaining time
        if (!proc[i].is_completed &&
            proc[i].arrival_time <= current_time &&
            proc[i].remaining_time > 0 &&
            proc[i].remaining_time < min_remaining) {

            min_remaining = proc[i].remaining_time;
            idx = i;
        }
    }

    // returns -1 if nothing is ready at this time
    return idx;
}

// Function to perform the SRTF scheduling (preemptive SJF)
void srtf(Process proc[]) {
    int time = 0;          // current time in the schedule
    int completed = 0;     // how many processes are fully done

    // initialize fields for each process
    for (int i = 0; i < n; i++) {
        proc[i].remaining_time = proc[i].burst_time; // start with full burst
        proc[i].waiting_time = 0;                    // will calc later
        proc[i].turnaround_time = 0;                 // will calc later
        proc[i].is_completed = 0;                    // none are done at start
    }

    printf("Execution order (SRTF): ");

    // run until all processes finished
    while (completed < n) {
        int idx = findNextProcess(proc, time);

        if (idx == -1) {
            // no process is ready right now, cpu is idle for this unit
            time++;
            continue;
        }

        // show which process runs at this time slice
        printf("P%d ", proc[idx].process_id);

        // run selected process for 1 unit of time (preemptive)
        proc[idx].remaining_time--;
        time++;

        // if this process just finished, compute its stats
        if (proc[idx].remaining_time == 0) {
            proc[idx].is_completed = 1;
            completed++;

            int finish_time = time; // finished at current time

            // turnaround = finish - arrival
            proc[idx].turnaround_time = finish_time - proc[idx].arrival_time;

            // waiting = turnaround - burst
            proc[idx].waiting_time = proc[idx].turnaround_time - proc[idx].burst_time;
        }
    }

    printf("\n");
}

// Function to print the processes and their details
void printProcesses(Process proc[]) {
    float total_wait = 0.0f;
    float total_turn = 0.0f;

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n",
               proc[i].process_id, proc[i].arrival_time, proc[i].burst_time,
               proc[i].waiting_time, proc[i].turnaround_time);

        total_wait += proc[i].waiting_time;
        total_turn += proc[i].turnaround_time;
    }

    // basic avg calcs, not fancy but works
    printf("Average Waiting Time = %.2f\n", total_wait / n);
    printf("Average Turnaround Time = %.2f\n", total_turn / n);
}

int main() {
// Initialize processes with their IDs, arrival times, and burst times
Process proc[] = {{1, 0, 8}, {2, 1, 4}, {3, 2, 9}, {4, 3, 5}};
n = sizeof(proc) / sizeof(proc[0]);

srtf(proc);
printProcesses(proc);

return 0;
}
