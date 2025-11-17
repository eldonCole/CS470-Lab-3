#include <stdio.h>

#define MAX_PROCESSES 100

// Structure to store all process attributes
typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;     // decreases as process runs
    int waiting_time;
    int turnaround_time;
} Process;

void calculateWaitingTimeAndExecutionOrder(Process p[], int n, int quantum) {
    int time = 0, done = 0;
    int queue[MAX_PROCESSES], front = 0, rear = 0;
    int in_queue[MAX_PROCESSES] = {0}; // tracks if a process has been added yet

    // Add processes that arirve at time 0
    for (int i = 0; i < n; i++) {
        if (p[i].arrival_time == 0) {
            queue[rear++] = i;
            in_queue[i] = 1;
        }
    }

    while (done < n) {
        // No ready processes  advance time to next arrival
        if (front == rear) {
            time++;
            for (int i = 0; i < n; i++) {
                if (!in_queue[i] && p[i].arrival_time <= time) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
            continue;
        }

        int i = queue[front++]; // dequeue next process

        if (p[i].remaining_time > 0) {
            // Process runs for min(remaining_time, quantum)
            int exec_time = (p[i].remaining_time > quantum) ? quantum : p[i].remaining_time;
            time += exec_time;
            p[i].remaining_time -= exec_time;

            // Check if new processes arrived while executing
            for (int j = 0; j < n; j++) {
                if (!in_queue[j] && p[j].arrival_time <= time) {
                    queue[rear++] = j;
                    in_queue[j] = 1;
                }
            }

            if (p[i].remaining_time > 0) {
                queue[rear++] = i; // still needs more CPU time  requeue
            } else {
                // Finished process  compute metrics
                p[i].waiting_time = time - p[i].arrival_time - p[i].burst_time;
                p[i].turnaround_time = p[i].waiting_time + p[i].burst_time;
                done++;
            }
        }
    }
}

// Helper to print per-process and average metrics
void printAverageTimes(Process p[], int n) {
    float total_waiting = 0, total_turnaround = 0;
    printf("\nProcess\tWaiting Time\tTurnaround Time\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\n",
               p[i].process_id, p[i].waiting_time, p[i].turnaround_time);

        total_waiting += p[i].waiting_time;
        total_turnaround += p[i].turnaround_time;
    }

    printf("Average Waiting Time = %.2f\n", total_waiting / n);
    printf("Average Turnaround Time = %.2f\n", total_turnaround / n);
}

int main() {
    int n = 4;
    int quantum = 2;

    // Initialize test processes
    Process p[] = {
        {1, 0, 5, 5, 0, 0},
        {2, 1, 4, 4, 0, 0},
        {3, 2, 2, 2, 0, 0},
        {4, 3, 1, 1, 0, 0}
    };

    calculateWaitingTimeAndExecutionOrder(p, n, quantum);
    printAverageTimes(p, n);
    return 0;
}
