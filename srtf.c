#include <stdio.h>

struct Process {
    int pid;
    int at;   // Arrival Time
    int bt;   // Burst Time
    int rt;   // Remaining Time
    int ct;   // Completion Time
    int tat;  // Turnaround Time
    int wt;   // Waiting Time
};

int main() {
    int n, time = 0, completed = 0, min_index;
    float total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    
    for (int i = 0; i < n; i++) {
        printf("Enter PID AT BT: ");
        scanf("%d %d %d", &p[i].pid, &p[i].at, &p[i].bt);
        p[i].rt = p[i].bt;
    }

    while (completed != n) {
        int min = 9999;
        min_index = -1;

  
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].rt > 0 && p[i].rt < min) {
                min = p[i].rt;
                min_index = i;
            }
        }

        if (min_index == -1) {
            time++;
            continue;
        }

        p[min_index].rt--;
        time++;
 
        if (p[min_index].rt == 0) {
            completed++;
            p[min_index].ct = time;

            p[min_index].tat = p[min_index].ct - p[min_index].at;
            p[min_index].wt = p[min_index].tat - p[min_index].bt;

            total_wt += p[min_index].wt;
            total_tat += p[min_index].tat;
        }
    }

   
    printf("\nWaiting Time:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d %d\n", p[i].pid, p[i].wt);
    }

    printf("\nTurnaround Time:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d %d\n", p[i].pid, p[i].tat);
    }

    printf("\nAverage Waiting Time: %.1f", total_wt / n);
    printf("\nAverage Turnaround Time: %.1f\n", total_tat / n);

    return 0;
}
