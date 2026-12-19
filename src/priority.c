/*
 * priority.c - Preemptive Priority Scheduling (OS CEP, Fall 2026)
 * Rules: smaller priority number = higher priority.
 *        A newly arrived higher-priority process preempts the running one.
 *        Equal priority -> earlier arrival time runs first (FCFS tie-break).
 *        Context switch time = 0 ms. Time advances in 1 ms steps.
 * Compile: gcc priority.c -o priority
 * Run:     ./priority
 */
#include <stdio.h>

#define N 5
#define MAXT 200

typedef struct {
    char name[4];
    char service[24];
    int at, bt, pr;
    int rem, start, ct;
} Process;

Process p[N] = {
    {"P1", "Student Portal",      0,  8, 2, 0, -1, 0},
    {"P2", "Examination System",  1,  4, 1, 0, -1, 0},
    {"P3", "Research Simulation", 2, 10, 4, 0, -1, 0},
    {"P4", "Data Analysis",       3,  6, 3, 0, -1, 0},
    {"P5", "File Processing",     4,  3, 2, 0, -1, 0}
};

int timeline[MAXT];

void print_gantt(int end_time)
{
    int segStart[MAXT], segEnd[MAXT], segProc[MAXT], segs = 0, i, t;

    for (t = 0; t < end_time; t++) {
        if (segs > 0 && segProc[segs - 1] == timeline[t]) {
            segEnd[segs - 1] = t + 1;
        } else {
            segProc[segs] = timeline[t];
            segStart[segs] = t;
            segEnd[segs] = t + 1;
            segs++;
        }
    }

    printf("\nGantt Chart Data:\n");
    printf("%-8s %-8s %-8s %-8s %-8s\n", "Segment", "Process", "Start", "End", "Duration");
    for (i = 0; i < segs; i++)
        printf("%-8d %-8s %-8d %-8d %-8d\n", i + 1,
               segProc[i] < 0 ? "IDLE" : p[segProc[i]].name,
               segStart[i], segEnd[i], segEnd[i] - segStart[i]);

    printf("\nGantt Chart:\n");
    for (i = 0; i < segs; i++) printf("+-----");
    printf("+\n");
    for (i = 0; i < segs; i++) printf("| %-4s", segProc[i] < 0 ? "IDLE" : p[segProc[i]].name);
    printf("|\n");
    for (i = 0; i < segs; i++) printf("+-----");
    printf("+\n");
    for (i = 0; i < segs; i++) printf("%-6d", segStart[i]);
    printf("%d\n", segEnd[segs - 1]);

    printf("\nContext switches: %d\n", segs - 1);
}

void print_results(int end_time)
{
    int i, sumTAT = 0, sumWT = 0, sumRT = 0, busy = 0;

    printf("\n%-8s %-4s %-4s %-4s %-6s %-4s %-5s %-5s %-5s\n",
           "Process", "AT", "BT", "PR", "Start", "CT", "TAT", "WT", "RT");
    for (i = 0; i < N; i++) {
        int tat = p[i].ct - p[i].at;
        int wt = tat - p[i].bt;
        int rt = p[i].start - p[i].at;
        sumTAT += tat; sumWT += wt; sumRT += rt; busy += p[i].bt;
        printf("%-8s %-4d %-4d %-4d %-6d %-4d %-5d %-5d %-5d\n",
               p[i].name, p[i].at, p[i].bt, p[i].pr, p[i].start, p[i].ct, tat, wt, rt);
    }
    printf("Total TAT = %d, Total WT = %d, Total RT = %d\n", sumTAT, sumWT, sumRT);
    printf("Average TAT = %.2f ms\n", (float)sumTAT / N);
    printf("Average WT  = %.2f ms\n", (float)sumWT / N);
    printf("Average RT  = %.2f ms\n", (float)sumRT / N);
    printf("Throughput  = %d processes / %d ms = %.3f processes per ms\n",
           N, end_time, (float)N / end_time);
    printf("CPU utilization = %d / %d = %.2f %% (context switch time = 0)\n",
           busy, end_time, 100.0 * busy / end_time);
}

int main(void)
{
    int t = 0, done = 0, prev = -1, i;

    for (i = 0; i < N; i++) p[i].rem = p[i].bt;

    printf("===== Preemptive Priority Scheduling =====\n");
    printf("(smaller number = higher priority, tie -> earlier arrival)\n\n");
    printf("Event log:\n");

    while (done < N) {
        int best = -1;

        for (i = 0; i < N; i++)
            if (p[i].at == t)
                printf("t=%-3d %s arrives (priority %d, burst %d)\n", t, p[i].name, p[i].pr, p[i].bt);

        for (i = 0; i < N; i++) {
            if (p[i].at <= t && p[i].rem > 0) {
                if (best == -1 || p[i].pr < p[best].pr ||
                    (p[i].pr == p[best].pr && p[i].at < p[best].at))
                    best = i;
            }
        }

        if (best == -1) {               /* no process ready: CPU idle */
            timeline[t] = -1;
            t++;
            prev = -1;
            continue;
        }

        if (best != prev) {
            if (prev != -1 && p[prev].rem > 0)
                printf("t=%-3d %s preempts %s (%s has %d ms left)\n",
                       t, p[best].name, p[prev].name, p[prev].name, p[prev].rem);
            else if (p[best].start != -1)
                printf("t=%-3d %s resumes\n", t, p[best].name);
            else
                printf("t=%-3d %s gets the CPU\n", t, p[best].name);
        }

        if (p[best].start == -1) p[best].start = t;
        p[best].rem--;
        timeline[t] = best;
        t++;
        prev = best;

        if (p[best].rem == 0) {
            p[best].ct = t;
            done++;
            printf("t=%-3d %s completes\n", t, p[best].name);
        }
    }

    print_gantt(t);
    print_results(t);
    return 0;
}
