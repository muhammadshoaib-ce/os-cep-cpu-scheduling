/*
 * rr.c - Round Robin Scheduling (OS CEP, Fall 2026)
 * Rules: FIFO ready queue, time quantum q (default 2 ms).
 *        A process that uses its full quantum goes to the tail of the queue.
 *        A process arriving at the same moment a quantum ends joins the
 *        queue BEFORE the preempted process. Priorities are not used.
 *        Context switch time = 0 ms. Time advances in 1 ms steps.
 * Compile: gcc rr.c -o rr
 * Run:     ./rr        (q = 2 ms, the report case)
 *          ./rr 4      (optional check with q = 4 ms)
 */
#include <stdio.h>
#include <stdlib.h>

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

int queue[MAXT * 2];
int head = 0, tail = 0;

void enqueue(int i) { queue[tail++] = i; }
int dequeue(void) { return queue[head++]; }
int queue_empty(void) { return head == tail; }

void print_queue(void)
{
    int k;
    if (queue_empty()) { printf("empty"); return; }
    for (k = head; k < tail; k++)
        printf("%s%s", p[queue[k]].name, k < tail - 1 ? ", " : "");
}

int main(int argc, char *argv[])
{
    int q = 2, t = 0, done = 0, cur = -1, used = 0, last = -1, i;
    int lastEnd[N], maxGap = 0;

    if (argc > 1) q = atoi(argv[1]);
    if (q <= 0) { printf("Time quantum must be positive\n"); return 1; }

    for (i = 0; i < N; i++) { p[i].rem = p[i].bt; lastEnd[i] = p[i].at; }

    printf("===== Round Robin Scheduling (q = %d ms) =====\n\n", q);
    printf("Ready queue trace (queue shown after each dispatch, front to back):\n");

    while (done < N) {
        /* 1) new arrivals join the tail first */
        for (i = 0; i < N; i++)
            if (p[i].at == t) {
                enqueue(i);
                printf("t=%-3d %s arrives\n", t, p[i].name);
            }

        /* 2) running process finished or used its full quantum */
        if (cur != -1) {
            if (p[cur].rem == 0) {
                cur = -1;
            } else if (used == q) {
                printf("t=%-3d %s quantum ends (%d ms left), goes to tail\n", t, p[cur].name, p[cur].rem);
                enqueue(cur);
                cur = -1;
            }
        }

        /* 3) dispatch the process at the front of the queue */
        if (cur == -1) {
            if (queue_empty()) {        /* CPU idle */
                timeline[t] = -1;
                t++;
                continue;
            }
            cur = dequeue();
            used = 0;
            if (t - lastEnd[cur] > maxGap) maxGap = t - lastEnd[cur];
            if (cur == last)
                printf("t=%-3d %s continues (no other process waiting) | queue: ", t, p[cur].name);
            else
                printf("t=%-3d dispatch %s | queue: ", t, p[cur].name);
            print_queue();
            printf("\n");
        }

        /* 4) run the selected process for 1 ms */
        if (p[cur].start == -1) p[cur].start = t;
        p[cur].rem--;
        used++;
        timeline[t] = cur;
        last = cur;
        t++;
        lastEnd[cur] = t;
        if (p[cur].rem == 0) {
            p[cur].ct = t;
            done++;
            printf("t=%-3d %s completes\n", t, p[cur].name);
        }
    }

    print_gantt(t);
    print_results(t);
    printf("Longest wait for a next CPU turn = %d ms (lecture bound (n-1)q = %d ms)\n",
           maxGap, (N - 1) * q);
    return 0;
}
