#include <stdio.h>
#include <limits.h>

// Process structure with completion flag
typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;     //decreases until zero
    int waiting_time;
    int turnaround_time;
    int is_completed;       // 1 when done
} Process;

//pick the ready process with the smallest remaining time
int findNextProcess(Process p[], int n, int time) {
    int idx = -1;
    int min_remain = INT_MAX;

    for (int i = 0; i < n; i++) {
        if (p[i].arrival_time <= time &&
            !p[i].is_completed &&
            p[i].remaining_time < min_remain) {

            min_remain = p[i].remaining_time;
            idx = i;
        }
    }
    return idx; // may return -1 if nothing is ready
}

void srtf(Process p[], int n) {
    int completed = 0, time = 0;

    // Loop until all processes complete
    while (completed < n) {

        int idx = findNextProcess(p, n, time);

        if (idx == -1) {
            time++; // no ready proscesses advance time
            continue;
        }

        p[idx].remaining_time--; // process executes for one time unit
        time++;

        if (p[idx].remaining_time == 0) {
            p[idx].is_completed = 1;
            completed++;

            // compute turnaround/waiting times
            p[idx].turnaround_time = time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
        }
    }
}

// Print each process metrics + averages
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

    // Test dataset
    Process p[] = {
        {1, 0, 8, 8, 0, 0, 0},
        {2, 1, 4, 4, 0, 0, 0},
        {3, 2, 9, 9, 0, 0, 0},
        {4, 3, 5, 5, 0, 0, 0}
    };

    srtf(p, n);
    printAverageTimes(p, n);
    return 0;
}
