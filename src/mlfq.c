/*
 * mlfq.c - Proposed strategy: three-level Multilevel Feedback Queue (MLFQ)
 *          with Round Robin in each queue and aging (OS CEP, Fall 2026)
 * Rules:
 *   Home queue by service type: priority 1 -> Q0, priority 2 -> Q1,
 *   priority 3 and 4 -> Q2.
 *   Quantum: Q0 = 4 ms, Q1 = 4 ms, Q2 = 8 ms (Round Robin inside each queue).
 *   Fixed priority between queues: Q0 > Q1 > Q2, preemptive.
 *   A preempted process, or one that used its full quantum, joins the tail
 *   of its queue and gets a new full quantum next time.
 *   Aging: a process waiting AGE_LIMIT ms or more in Q1 or Q2 is promoted
 *   one level for its next time slice, then returns to its home queue.
 *   Order at each 1 ms tick: arrivals, finish/quantum check, aging,
 *   preemption check, dispatch. Context switch time = 0 ms.
 * Compile: gcc mlfq.c -o mlfq
 * Run:     ./mlfq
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

#define LEVELS 3
#define AGE_LIMIT 15

int quantum[LEVELS] = {4, 4, 8};
int q[LEVELS][MAXT * 2];
int qlen[LEVELS] = {0, 0, 0};
int home[N], lvl[N], since[N];

void push(int L, int i) { q[L][qlen[L]++] = i; }

int pop_front(int L)
{
    int k, x = q[L][0];
    for (k = 1; k < qlen[L]; k++) q[L][k - 1] = q[L][k];
    qlen[L]--;
    return x;
}

void remove_at(int L, int pos)
{
    int k;
    for (k = pos + 1; k < qlen[L]; k++) q[L][k - 1] = q[L][k];
    qlen[L]--;
}

int top_level(void)
{
    int L;
    for (L = 0; L < LEVELS; L++)
        if (qlen[L] > 0) return L;
    return -1;
}

void print_queues(void)
{
    int L, k;
    for (L = 0; L < LEVELS; L++) {
        printf(" Q%d=[", L);
        for (k = 0; k < qlen[L]; k++)
            printf("%s%s", p[q[L][k]].name, k < qlen[L] - 1 ? "," : "");
        printf("]");
    }
}

int main(void)
{
    int t = 0, done = 0, cur = -1, used = 0, i, L, k, top;

    for (i = 0; i < N; i++) {
        p[i].rem = p[i].bt;
        home[i] = (p[i].pr == 1) ? 0 : (p[i].pr == 2) ? 1 : 2;
        lvl[i] = home[i];
    }

    printf("===== Proposed MLFQ with Round Robin and Aging =====\n");
    printf("Q0: q=%d ms  Q1: q=%d ms  Q2: q=%d ms  Aging limit = %d ms\n\n",
           quantum[0], quantum[1], quantum[2], AGE_LIMIT);
    printf("Event log (queues shown after each dispatch):\n");

    while (done < N) {
        /* 1) arrivals join the tail of their home queue */
        for (i = 0; i < N; i++)
            if (p[i].at == t) {
                push(home[i], i);
                since[i] = t;
                printf("t=%-3d %s arrives -> Q%d\n", t, p[i].name, home[i]);
            }

        /* 2) running process finished or used its quantum */
        if (cur != -1) {
            if (p[cur].rem == 0) {
                cur = -1;
            } else if (used == quantum[lvl[cur]]) {
                printf("t=%-3d %s used its %d ms quantum (%d ms left) -> tail of home Q%d\n",
                       t, p[cur].name, quantum[lvl[cur]], p[cur].rem, home[cur]);
                lvl[cur] = home[cur];
                push(lvl[cur], cur);
                since[cur] = t;
                cur = -1;
            }
        }

        /* 3) aging: promote a process that waited AGE_LIMIT ms or more */
        for (L = 1; L < LEVELS; L++) {
            k = 0;
            while (k < qlen[L]) {
                i = q[L][k];
                if (t - since[i] >= AGE_LIMIT) {
                    remove_at(L, k);
                    lvl[i] = L - 1;
                    push(L - 1, i);
                    printf("t=%-3d AGING: %s waited %d ms in Q%d -> promoted to Q%d\n",
                           t, p[i].name, t - since[i], L, L - 1);
                    since[i] = t;
                } else {
                    k++;
                }
            }
        }

        /* 4) preemption: a higher queue now has a ready process */
        top = top_level();
        if (cur != -1 && top != -1 && top < lvl[cur]) {
            printf("t=%-3d %s preempted by Q%d (%d ms left) -> tail of Q%d\n",
                   t, p[cur].name, top, p[cur].rem, lvl[cur]);
            push(lvl[cur], cur);
            since[cur] = t;
            cur = -1;
        }

        /* 5) dispatch from the highest non-empty queue */
        if (cur == -1) {
            top = top_level();
            if (top == -1) {            /* CPU idle */
                timeline[t] = -1;
                t++;
                continue;
            }
            cur = pop_front(top);
            used = 0;
            printf("t=%-3d dispatch %s from Q%d (quantum %d ms) |", t, p[cur].name, top, quantum[top]);
            print_queues();
            printf("\n");
        }

        /* 6) run for 1 ms */
        if (p[cur].start == -1) p[cur].start = t;
        p[cur].rem--;
        used++;
        timeline[t] = cur;
        t++;
        if (p[cur].rem == 0) {
            p[cur].ct = t;
            done++;
            printf("t=%-3d %s completes\n", t, p[cur].name);
        }
    }

    print_gantt(t);
    print_results(t);
    return 0;
}
