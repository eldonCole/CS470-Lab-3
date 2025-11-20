#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int waiting_time;
    int turnaround_time;
} Process;

// Function to calculate waiting times and execution order for all processes
void calculateWaitingTimeAndExecutionOrder(Process proc[], int n, int quantum) {
    int time = 0;                     // current time in the simulation
    int finished = 0;                 // number of completed processes
    int done_in_cycle;                // flag to check if anything ran
    int i;

    // local arrays to track remaining time and completion time
    int remaining[100];
    int completion[100];

    // initialize remaining times and other fields
    for (i = 0; i < n; i++) {
        remaining[i] = proc[i].burst_time;  // each process starts with full burst
        proc[i].waiting_time = 0;           // init waiting
        proc[i].turnaround_time = 0;        // init turnaround
        completion[i] = 0;                  // will be set when process finishes
    }

    printf("Execution order (RR): ");

    // keep looping till all processes are done
    while (finished < n) {
        done_in_cycle = 0;  // reset for this outer pass

        for (i = 0; i < n; i++) {
            // only run procs that have arrived and still have work
            if (remaining[i] > 0 && proc[i].arrival_time <= time) {
                done_in_cycle = 1;   // at least one proc ran this cycle

                printf("P%d ", proc[i].process_id); // show which process got CPU

                // decide how long to run: either quantum or remaining time
                int run_time = (remaining[i] > quantum) ? quantum : remaining[i];

                // advance time and reduce remaining burst
                time += run_time;
                remaining[i] -= run_time;

                // if the process just finished, record its completion time
                if (remaining[i] == 0) {
                    completion[i] = time;
                    finished++;
                }
            }
        }

        // if nothing was ready to run in this cycle, move time foward by 1
        if (!done_in_cycle) {
            time++;
        }
    }

    printf("\n");

    // after we know completion times, we can compute waiting times
    for (i = 0; i < n; i++) {
        // turnaround = completion - arrival
        proc[i].turnaround_time = completion[i] - proc[i].arrival_time;

        // waiting = turnaround - burst
        proc[i].waiting_time = proc[i].turnaround_time - proc[i].burst_time;
    }
}

// Function to calculate turnaround times for all processes
void calculateTurnaroundTime(Process proc[], int n) {
    // already computed in calculateWaitingTimeAndExecutionOrder,
    // but we keep this function to match template & spec
    for (int i = 0; i < n; i++) {
        // just ensure turnaround is consistent in case of future changes
        proc[i].turnaround_time = proc[i].waiting_time + proc[i].burst_time;
    }
}

void roundRobin(Process proc[], int n, int quantum) {
    calculateWaitingTimeAndExecutionOrder(proc, n, quantum);
    calculateTurnaroundTime(proc, n);
}

void printProcesses(Process proc[], int n) {
    float total_wait = 0.0f, total_turn = 0.0f;

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n",
               proc[i].process_id, proc[i].arrival_time, proc[i].burst_time,
               proc[i].waiting_time, proc[i].turnaround_time);

        total_wait += proc[i].waiting_time;
        total_turn += proc[i].turnaround_time;
    }

    printf("Average Waiting Time = %.2f\n", total_wait / n);
    printf("Average Turnaround Time = %.2f\n", total_turn / n);
}


int main() {
    // Initial processes: only first 3 fields set (rest default to 0)
    Process proc[] = {{1, 0, 24}, {2, 0, 3}, {3, 0, 3}};
    int n = sizeof(proc) / sizeof(proc[0]); // Number of processes
    int quantum = 4;                        // Time quantum for Round Robin scheduling

    roundRobin(proc, n, quantum);
    printProcesses(proc, n);

    return 0;
}
