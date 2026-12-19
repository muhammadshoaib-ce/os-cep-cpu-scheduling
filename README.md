<a name="top"></a>

<div align="center">

# CPU Scheduling for a University Computing Server

**Preemptive Priority and Round Robin compared on a five process workload, with a proposed three level Multilevel Feedback Queue with aging, written in C and run on Ubuntu**

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Ubuntu%20Linux-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)
![Course](https://img.shields.io/badge/Course-Operating%20Systems-7C3AED?style=for-the-badge)
![Algorithms](https://img.shields.io/badge/Algorithms-Priority%20%7C%20RR%20%7C%20MLFQ-4F46E5?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen?style=for-the-badge)

<img src="assets/cover.jpeg" alt="CPU Scheduling for a University Computing Server" width="100%">

**Complex Engineering Problem (CEP), Operating Systems, Fall 2026**
Department of Computer Engineering, Bahria University Islamabad

</div>

---

<details>
<summary><b>Table of Contents</b></summary>
<br>

- [Overview](#overview)
- [The Problem](#the-problem)
- [Given Process Information](#given-process-information)
- [Assumptions](#assumptions)
- [Build Pipeline](#build-pipeline)
- [Task 1: Algorithm Selection](#task-1-algorithm-selection)
- [Task 2: Scheduling Simulation](#task-2-scheduling-simulation)
- [Task 3: Performance Comparison](#task-3-performance-comparison)
- [Task 4: Proposed MLFQ Strategy](#task-4-proposed-mlfq-strategy)
- [Program Output Proof](#program-output-proof)
- [All Verification Checks](#all-verification-checks)
- [Conclusion](#conclusion)
- [Every Parameter and Why](#every-parameter-and-why)
- [Repository Structure](#repository-structure)
- [Getting Started](#getting-started)
- [Limitations](#limitations)
- [Future Work](#future-work)
- [References](#references)
- [Authors](#authors)

</details>

---

## Overview

A university runs one central computing server. It hosts the student portal, the examination system, research simulations, data analysis and file processing. At peak hours these services compete for the CPU. Some need an answer at once, others need a long stretch of CPU time. The existing scheduling strategy gives poor response time, poor fairness and poor CPU use.

This project analyses that workload and designs a better CPU scheduling strategy. It answers four questions:

1. **Which two algorithms should be studied?** Preemptive Priority Scheduling and Round Robin with a 2 ms quantum.
2. **What do their schedules look like?** Gantt charts, and CT, TAT, WT and RT for every process.
3. **Which one suits the server better?** Priority wins on waiting time, turnaround time and exam speed. Round Robin wins on response time.
4. **Can a better strategy be built?** A three level Multilevel Feedback Queue with Round Robin inside each queue and aging, which keeps the exam fast and shares the CPU more fairly.

> [!NOTE]
> Every schedule was **first worked out by hand**, then checked with a Python simulator and with **three C programs** compiled with gcc and run on Ubuntu. The terminal screenshots in this repository are real outputs and match every hand calculation. The proposed design is a **worked example on the given workload**. It was not tested on a real server.

<div align="right"><a href="#top">Back to top</a></div>

---

## The Problem

The CEP gives four tasks. The marks are shown as given.

| Task | Requirement | Marks | Where |
|:--:|---|:--:|:--:|
| 1 | Select two algorithms from FCFS, SJF, Priority and Round Robin, and justify the choice by responsiveness and fairness | 3 | [Task 1](#task-1-algorithm-selection) |
| 2 | Draw Gantt charts for both algorithms and calculate CT, TAT, WT and RT | 5 | [Task 2](#task-2-scheduling-simulation) |
| 3 | Calculate average WT and TAT, compare, and name the more suitable algorithm | 4 | [Task 3](#task-3-performance-comparison) |
| 4 | Propose a strategy for fast exam response, fair CPU allocation, starvation prevention and efficient CPU use | 4 | [Task 4](#task-4-proposed-mlfq-strategy) |

<div align="right"><a href="#top">Back to top</a></div>

---

## Given Process Information

| Process | Service | Arrival Time (ms) | Burst Time (ms) | Priority |
|:--:|---|:--:|:--:|:--:|
| P1 | Student Portal | 0 | 8 | 2 |
| P2 | Examination System | 1 | 4 | 1 |
| P3 | Research Simulation | 2 | 10 | 4 |
| P4 | Data Analysis | 3 | 6 | 3 |
| P5 | File Processing | 4 | 3 | 2 |

A **smaller priority number means a higher priority**. The total CPU burst is **31 ms**, so the CPU is busy for 31 ms with no idle time.

### Formulas

| Metric | Meaning | Formula |
|---|---|---|
| CT | Completion Time | read from the Gantt chart |
| TAT | Turnaround Time | CT - AT |
| WT | Waiting Time | TAT - BT |
| RT | Response Time | first CPU time - AT |
| Throughput | Processes finished per ms | 5 / 31 = 0.161 |
| CPU utilization | Busy time / total time | 31 / 31 = 100 percent |

A quick check that always holds: **average TAT - average WT = average burst = 6.2 ms**. Every schedule in this repository passes it.

<div align="right"><a href="#top">Back to top</a></div>

---

## Assumptions

The CEP does not state everything, so these assumptions were fixed before any calculation.

| No. | Assumption |
|:--:|---|
| A1 | Round Robin time quantum **q = 2 ms**. Checks with q = 4 and q = 8 are also shown |
| A2 | Priority Scheduling is **preemptive** |
| A3 | Context switch time is **0 ms**. Switches are counted separately |
| A4 | Equal priority is broken by the **earlier arrival** (P1 before P5) |
| A5 | In Round Robin a new arrival joins the queue **before** the process that was just preempted |
| A6 | Each process has **one CPU burst**, no I/O, and the server has **one core** |
| A7 | The CEP says 20 marks but the four tasks add up to 16, so the other 4 marks are assumed to be for the report |
| A8 | All scheduling decisions happen on whole milliseconds |

<div align="right"><a href="#top">Back to top</a></div>

---

## Build Pipeline

The work was done in this order, and the sections below follow it.

```
Step 1    Read the CEP, fix the assumptions
Task 1    Select two algorithms            ->  Preemptive Priority and Round Robin
Task 2    Gantt charts and metrics         ->  CT, TAT, WT, RT worked by hand
Check     Verify the hand results          ->  Python simulator, three C programs on Ubuntu
Task 3    Compare and choose               ->  averages, quantum check, suitability
Task 4    Propose a better strategy        ->  three level MLFQ with aging
```

<div align="center">
<img src="assets/charts/fig-01-scheduling-flow.png" alt="CPU scheduling flow" width="85%">
</div>

The path of a process through the system. The four scheduler decision points are marked as preemptive or non-preemptive.

<div align="right"><a href="#top">Back to top</a></div>

---

## Task 1: Algorithm Selection

**Goal:** pick the two algorithms that best match what the server needs.

The server needs four things: a fast exam response, fair CPU sharing, no starvation and little wasted CPU time.

| Algorithm | Avg WT on this workload | Verdict |
|---|:--:|---|
| FCFS | 12.0 ms | Rejected. A long process at the front delays everyone behind it (convoy effect), and the exam gets no priority. The exam system waits 7 ms for its first CPU turn |
| SJF (non-preemptive) | 9.0 ms | Rejected. Burst times must be known in advance, long jobs can starve, and the exam waits 10 ms for its first CPU turn |
| **Preemptive Priority** | **8.6 ms** | **Selected.** The exam system has priority 1, so it gets the CPU the moment it arrives |
| **Round Robin, q = 2 ms** | **15.4 ms** | **Selected.** Every process gets a turn in a fixed time, so sharing is fair and response time is the best |

> **Why these two:** Priority covers the **fast exam response** requirement and Round Robin covers the **fair CPU allocation** requirement. They also behave very differently, so comparing them is useful.

<div align="right"><a href="#top">Back to top</a></div>

---

## Task 2: Scheduling Simulation

**Goal:** draw both schedules and calculate CT, TAT, WT and RT.

### Algorithm 1: Preemptive Priority

```
P1 (0-1) | P2 (1-5) | P1 (5-12) | P5 (12-15) | P4 (15-21) | P3 (21-31)
```

P2 arrives at 1 ms with priority 1 and **preempts P1** at once. At 5 ms P1 and P5 both have priority 2, and P1 runs first because it arrived earlier (A4).

<div align="center">
<img src="assets/charts/fig-02-gantt-priority.png" alt="Priority Gantt chart" width="100%">
<br><br>
<img src="assets/charts/fig-03-timeline-priority.png" alt="Priority process timeline" width="100%">
</div>

The timeline shows one row per process with its arrival, its running time and its waiting time shaded.

| Process | AT | BT | Priority | CT | TAT | WT | RT |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| P1 | 0 | 8 | 2 | 12 | 12 | 4 | 0 |
| P2 | 1 | 4 | 1 | 5 | 4 | **0** | **0** |
| P3 | 2 | 10 | 4 | 31 | 29 | 19 | 19 |
| P4 | 3 | 6 | 3 | 21 | 18 | 12 | 12 |
| P5 | 4 | 3 | 2 | 15 | 11 | 8 | 8 |
| **Average** | | | | | **14.8** | **8.6** | **7.8** |

Context switches: **5**.

### Algorithm 2: Round Robin (q = 2 ms)

```
P1 (0-2) | P2 (2-4) | P3 (4-6) | P1 (6-8) | P4 (8-10) | P5 (10-12) | P2 (12-14) | P3 (14-16) |
P1 (16-18) | P4 (18-20) | P5 (20-21) | P3 (21-23) | P1 (23-25) | P4 (25-27) | P3 (27-31)
```

<div align="center">
<img src="assets/charts/fig-04-rr-ready-queue.png" alt="Round Robin ready queue" width="85%">
</div>

The ready queue at every dispatch, from 0 to 31 ms. At 27 ms only P3 is left, so it keeps the CPU to the end.

<div align="center">
<img src="assets/charts/fig-05-gantt-rr-q2.png" alt="Round Robin Gantt chart" width="100%">
<br><br>
<img src="assets/charts/fig-06-timeline-rr-q2.png" alt="Round Robin process timeline" width="100%">
</div>

| Process | AT | BT | CT | TAT | WT | RT |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| P1 | 0 | 8 | 25 | 25 | 17 | 0 |
| P2 | 1 | 4 | 14 | 13 | 9 | 1 |
| P3 | 2 | 10 | 31 | 29 | 19 | 2 |
| P4 | 3 | 6 | 27 | 24 | 18 | 5 |
| P5 | 4 | 3 | 21 | 17 | 14 | 6 |
| **Average** | | | | **21.6** | **15.4** | **2.8** |

Context switches: **14**.

<div align="right"><a href="#top">Back to top</a></div>

---

## Task 3: Performance Comparison

**Goal:** compare the two algorithms and name the more suitable one.

| Metric | Priority | Round Robin (q = 2) | Better |
|---|:--:|:--:|:--:|
| Average WT | **8.6 ms** | 15.4 ms | Priority |
| Average TAT | **14.8 ms** | 21.6 ms | Priority |
| Average RT | 7.8 ms | **2.8 ms** | Round Robin |
| Exam system (P2) WT | **0 ms** | 9 ms | Priority |
| Longest single WT | 19 ms (P3) | 19 ms (P3) | Equal |
| Context switches | **5** | 14 | Priority |
| Throughput | 0.161 per ms | 0.161 per ms | Equal |
| CPU utilization | 100 percent | 100 percent | Equal |

<div align="center">
<img src="assets/charts/fig-07-average-comparison.png" alt="Average WT TAT RT comparison" width="85%">
</div>

> ### Result: Preemptive Priority is the more suitable of the two
> The main requirement is a **fast exam response**. Priority gives the exam system a waiting time and a response time of **0 ms**, and it has the best average WT and TAT with the fewest switches. Its weakness is that the long Research Simulation (P3) waits 19 ms and could starve if high priority work kept arriving. That is what [Task 4](#task-4-proposed-mlfq-strategy) fixes.

### Effect of the Round Robin quantum

| q | Avg WT | Avg TAT | Avg RT | Context switches | Longest wait for a next turn | Bound (n-1)q |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| 2 ms | 15.4 | 21.6 | **2.8** | 14 | 8 ms | 8 ms |
| 4 ms | 13.8 | 20.0 | 6.0 | 8 | 15 ms | 16 ms |
| 8 ms | **13.0** | **19.2** | 11.2 | **5** | 22 ms | 32 ms |

A small quantum gives a better response but more switches. A large quantum gives fewer switches but Round Robin starts to behave like FCFS, and response gets worse. In every case no process waited longer than the **(n-1)q** bound from the lecture, so Round Robin never starves a process.

### Context switch cost (illustration only)

The report uses a switch time of 0 ms (A3). To show why the switch count matters, a time of **0.5 ms per switch** was tried as an illustration only. CPU utilization then drops to **92.54 percent** for Priority (5 switches) and **81.58 percent** for Round Robin (14 switches). With a realistic 0.01 ms the values are 99.84 and 99.55 percent.

<div align="right"><a href="#top">Back to top</a></div>

---

## Task 4: Proposed MLFQ Strategy

**Goal:** keep the fast exam response of Priority, the fairness of Round Robin, and stop long processes from starving.

### Idea

A **three level Multilevel Feedback Queue (MLFQ) with Round Robin inside each queue and aging**. Queues are served by fixed priority, so the exam is always first. Inside a queue the processes share the CPU in Round Robin. A process that waits too long is moved up for one time slice, so nothing is left behind.

<div align="center">
<img src="assets/charts/fig-08-mlfq-architecture.png" alt="MLFQ architecture" width="100%">
</div>

The three queues, their quantum, the order they are served, the aging promotion and the return path. The queue contents shown are at t = 5 ms.

| Queue | Home of | Processes | Quantum | Served |
|:--:|---|---|:--:|---|
| **Q0** | Priority 1 | P2 (exam) | 4 ms | First |
| **Q1** | Priority 2 | P1, P5 | 4 ms | Only if Q0 is empty |
| **Q2** | Priority 3 and 4 | P4, P3 | 8 ms | Only if Q0 and Q1 are empty |

### Rules

1. A new process joins the tail of its **home queue**, chosen by its service type.
2. The CPU always goes to the **highest non-empty queue**. Inside a queue it is Round Robin with that queue's quantum.
3. A process that arrives in a higher queue **preempts** the running one, which goes to the tail of its own queue.
4. **Aging:** a process that has waited **15 ms or more** is moved up one level for its **next slice only**, then returns to its home queue.
5. Order at every 1 ms tick: arrivals, finish and quantum check, aging, preemption check, dispatch.

> [!NOTE]
> **MLQ or MLFQ?** In a plain Multilevel Queue a process stays in one queue for ever. Here a process can move between queues because of aging, which is exactly what makes this a **Multilevel Feedback Queue**.

<div align="center">
<img src="assets/charts/fig-09-mlfq-flowchart.png" alt="MLFQ scheduler flowchart" width="60%">
</div>

### Result on the given workload

```
P1 (0-1) | P2 (1-5) | P1 (5-9) | P5 (9-12) | P1 (12-15) | P3 (15-18) | P4 (18-22) | P3 (22-29) | P4 (29-31)
```

What happens: P2 arrives at 1 ms and preempts P1. At **18 ms** aging fires, because P4 has waited since 3 ms. P4 moves from Q2 to Q1 and takes the CPU from P3, then goes back to its home queue after one slice.

<div align="center">
<img src="assets/charts/fig-10-gantt-mlfq.png" alt="Proposed MLFQ Gantt chart" width="100%">
<br><br>
<img src="assets/charts/fig-11-timeline-mlfq.png" alt="Proposed MLFQ process timeline" width="100%">
</div>

| Process | AT | BT | CT | TAT | WT | RT |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| P1 | 0 | 8 | 15 | 15 | 7 | 0 |
| P2 | 1 | 4 | 5 | 4 | **0** | **0** |
| P3 | 2 | 10 | 29 | 27 | 17 | 13 |
| P4 | 3 | 6 | 31 | 28 | 22 | 15 |
| P5 | 4 | 3 | 12 | 8 | 5 | 5 |
| **Average** | | | | **16.4** | **10.2** | **6.6** |

Context switches: **8**. Without aging, P4 would first run at 23 ms instead of 18 ms (RT 20 instead of 15).

### Comparison of all three

| Metric | Priority | Round Robin (q = 2) | **Proposed MLFQ** |
|---|:--:|:--:|:--:|
| Average WT | **8.6** | 15.4 | 10.2 |
| Average TAT | **14.8** | 21.6 | 16.4 |
| Average RT | 7.8 | **2.8** | 6.6 |
| Exam system (P2) WT and RT | **0 and 0** | 9 and 1 | **0 and 0** |
| Context switches | **5** | 14 | 8 |
| Can a long process starve | Yes | No | No (aging) |

<div align="center">
<img src="assets/charts/fig-12-per-process-wt-rt.png" alt="Per process WT and RT" width="100%">
</div>

The proposed design gives the exam the same 0 ms as Priority, a better average response than Priority, and far fewer switches than Round Robin. It pays for this with a slightly higher average waiting time than Priority (10.2 ms against 8.6 ms).

### Requirements check

| Requirement | How the design meets it |
|---|---|
| Fast exam response | Exam is alone in Q0, the top queue, and preempts everything. WT = RT = 0 ms |
| Fair CPU allocation | Round Robin inside each queue, so same level processes take turns |
| Starvation prevention | Aging moves a long waiting process up one level |
| Efficient CPU use | Quantum of 4 and 8 ms keeps switches low (8 against 14) and the CPU is never idle |

<div align="right"><a href="#top">Back to top</a></div>

---

## Program Output Proof

Three C programs reproduce the report on Ubuntu. Each one moves the clock in **1 ms steps** and prints an event log, Gantt chart data, a text Gantt chart, the results table, the averages, throughput, CPU utilization and the number of context switches.

| Program | Algorithm |
|---|---|
| [`src/priority.c`](src/priority.c) | Preemptive Priority Scheduling |
| [`src/rr.c`](src/rr.c) | Round Robin, quantum from the command line (default 2 ms) |
| [`src/mlfq.c`](src/mlfq.c) | Proposed MLFQ with Round Robin and aging |

<div align="center">

| Priority results | Round Robin (q = 2) results | MLFQ results |
|:--:|:--:|:--:|
| <img src="assets/terminal/08_priority_results_table.png" width="100%"> | <img src="assets/terminal/11_rr_q2_results_table.png" width="100%"> | <img src="assets/terminal/14_mlfq_results_table.png" width="100%"> |

</div>

The terminal outputs match the hand calculations exactly. All 20 screenshots (source files in nano, gcc version, compilation, event logs, Gantt charts and results for every run) are in [`assets/terminal`](assets/terminal).

<div align="right"><a href="#top">Back to top</a></div>

---

## All Verification Checks

| No. | Check | Result |
|:--:|---|:--:|
| V1 | Gantt durations add up to 31 ms for every schedule | Pass |
| V2 | Every process runs for exactly its burst time | Pass |
| V3 | No process starts before its arrival time | Pass |
| V4 | Total WT = total TAT - 31 | Pass |
| V5 | Average TAT - average WT = 6.2 ms for every schedule | Pass |
| V6 | Python simulator matches the hand results (Priority, RR q = 2, 4, 8, MLFQ) | Pass |
| V7 | `priority.c` output matches the hand results | Pass |
| V8 | `rr.c` output matches the hand results for q = 2, 4 and 8 | Pass |
| V9 | `mlfq.c` output matches the hand results, aging fires at 18 ms | Pass |
| V10 | Round Robin longest wait stays within (n-1)q (8, 15, 22 ms against 8, 16, 32 ms) | Pass |
| V11 | All three programs compile with `gcc -Wall -Wextra` with no warnings | Pass |

**11 of 11 checks passed.**

<div align="right"><a href="#top">Back to top</a></div>

---

## Conclusion

| Question | Answer |
|---|---|
| Which two algorithms were chosen? | **Preemptive Priority** for fast exam response and **Round Robin (q = 2 ms)** for fairness |
| Which suits the server better? | **Priority.** Average WT 8.6 ms, TAT 14.8 ms, exam WT 0 ms. Round Robin has the best average RT, 2.8 ms |
| What is the weakness of each? | Priority can starve a long process (P3 waits 19 ms). Round Robin raises average WT to 15.4 ms and uses 14 switches |
| What is the proposed strategy? | A **three level MLFQ with Round Robin and aging** |
| What does it achieve? | Exam WT and RT of 0 ms, average WT 10.2 ms, TAT 16.4 ms, RT 6.6 ms, 8 switches, and aging stops starvation |
| How was it checked? | By hand, by a Python simulator, and by three C programs run on Ubuntu |

<div align="right"><a href="#top">Back to top</a></div>

---

## Every Parameter and Why

| Parameter | Value | Reason |
|---|:--:|---|
| Round Robin quantum | 2 ms | Smaller than every burst, so each process gets its first turn quickly. Gives the best average RT. q = 4 and 8 were also tested |
| Q0 quantum | 4 ms | The exam burst is 4 ms, so it finishes in one slice with no extra switch |
| Q1 quantum | 4 ms | Same slice as Q0, so Q0 and Q1 processes feel equally responsive |
| Q2 quantum | 8 ms | Long jobs get long slices, which means fewer switches |
| Number of queues | 3 | One per service class: exam, interactive, background |
| Aging limit | 15 ms | About half of the 31 ms workload. On this workload it fires once, for P4 at 18 ms. It was chosen for this workload and not tuned on others |
| Aging promotion | One level, one slice | The process gets its turn and then goes back, so the queue order is not destroyed |
| Time step | 1 ms | All arrivals and bursts are whole milliseconds (A8) |
| Context switch time | 0 ms | Stated assumption A3. Switches are still counted |

<div align="right"><a href="#top">Back to top</a></div>

---

## Repository Structure

```
os-cep-cpu-scheduling/
|
|-- src/
|   |-- priority.c                       Preemptive Priority Scheduling
|   |-- rr.c                             Round Robin (quantum from the command line)
|   `-- mlfq.c                           Proposed MLFQ with Round Robin and aging
|
|-- docs/
|   |-- OS_CEP_CPU_Scheduling_Final_Report.pdf        full report
|   `-- OS_CEP_Fall2026_Problem_Statement.pdf         original CEP handout
|
|-- assets/
|   |-- cover.jpeg                       image at the top of this page
|   |-- charts/                          fig-01 to fig-12, numbered as in the report
|   `-- terminal/                        20 Ubuntu screenshots, numbered 01 to 20
|
|-- .gitignore                           keeps compiled programs out of the repository
`-- README.md
```

| Folder | What is in it |
|---|---|
| `src` | The three C programs. Compile and run these |
| `docs` | The final report and the original assignment |
| `assets/charts` | Gantt charts, timelines, the ready queue picture and the MLFQ design figures |
| `assets/terminal` | Screenshots of the programs compiled and run on Ubuntu |

<div align="right"><a href="#top">Back to top</a></div>

---

## Getting Started

### Requirements

- **Ubuntu Linux** (the screenshots were taken on Ubuntu in a VMware virtual machine)
- **gcc**. Check with `gcc --version`. If it is missing: `sudo apt update && sudo apt install build-essential`

### Steps

**1. Clone the repository**

```bash
git clone https://github.com/muhammadshoaib-ce/os-cep-cpu-scheduling.git
cd os-cep-cpu-scheduling/src
```

**2. Check that you are in the right folder**

```bash
pwd
ls
```

The three files `mlfq.c`, `priority.c` and `rr.c` must be listed.

**3. Compile**

```bash
gcc priority.c -o priority
gcc rr.c -o rr
gcc mlfq.c -o mlfq
```

There must be no errors and no warnings. To compile with all warnings on, add `-Wall -Wextra`.

**4. Run**

```bash
./priority        # Preemptive Priority Scheduling
./rr              # Round Robin, q = 2 ms (the report case)
./mlfq            # Proposed MLFQ with aging
./rr 4            # Round Robin quantum check, q = 4 ms
./rr 8            # Round Robin quantum check, q = 8 ms
```

To save an output to a file, or to read a long output one screen at a time:

```bash
./mlfq | tee mlfq_output.txt
./mlfq | less        # space to scroll, q to quit
```

**5. Check your output against these values**

| Command | Avg WT | Avg TAT | Avg RT | Context switches |
|---|:--:|:--:|:--:|:--:|
| `./priority` | 8.60 ms | 14.80 ms | 7.80 ms | 5 |
| `./rr` | 15.40 ms | 21.60 ms | 2.80 ms | 14 |
| `./mlfq` | 10.20 ms | 16.40 ms | 6.60 ms | 8 |
| `./rr 4` | 13.80 ms | 20.00 ms | 6.00 ms | 8 |
| `./rr 8` | 13.00 ms | 19.20 ms | 11.20 ms | 5 |

CPU utilization is 100 percent and throughput is 0.161 processes per ms in every case.

**Another way to start:** instead of cloning, type each program yourself in nano, as in the lab:

```bash
mkdir ~/os_cep && cd ~/os_cep
nano priority.c      # paste the code, Ctrl+O, Enter, Ctrl+X
nano rr.c
nano mlfq.c
```

**To clean up the compiled files:**

```bash
rm -f priority rr mlfq
```

<div align="right"><a href="#top">Back to top</a></div>

---

## Limitations

Stated openly, because they affect how the results should be read.

1. **One small workload.** Five processes and 31 ms. The ranking of the algorithms is correct for this workload and may change for another one.
2. **Single core, single CPU burst, no I/O.** Real processes alternate between CPU and I/O (A6).
3. **Context switch time is 0 ms.** The overhead figures in Task 3 are an illustration, not a measurement (A3).
4. **Burst times are known in advance.** They are given in the CEP. A real server would have to predict them.
5. **The MLFQ was not tested on a real server.** It is a deterministic worked example. The queue quanta (4, 4, 8) and the aging limit (15 ms) were chosen for this workload and were not tuned.
6. **Aging does not lower the worst wait here.** The longest wait in the MLFQ run is 22 ms (P4), against 19 ms in the Priority run (P3). Aging guarantees that no process waits for ever when new work keeps arriving, which a fixed five process workload does not test.
7. **Fixed home queues.** The queue of a process is chosen by its service type, not by how it behaves.
8. **Mark assumption.** The extra 4 marks in the CEP are assumed to be for the report (A7).

<div align="right"><a href="#top">Back to top</a></div>

---

## Future Work

- Add I/O bursts and several CPU bursts per process
- Test on a random workload with many processes and compare the three strategies on average
- Tune the queue quanta and the aging limit by simulation
- Add a queueing model (Little's law, n = lambda x W) to estimate server load
- Extend the programs to several CPU cores
- Add real context switch costs measured on a machine

<div align="right"><a href="#top">Back to top</a></div>

---

## References

1. Silberschatz A., Galvin P.B., Gagne G. **Operating System Concepts**, 9th ed., Wiley, 2013. Chapter 6: CPU Scheduling.
2. Course lecture slides, **Chapter 6: CPU Scheduling**, Operating Systems, Bahria University.
3. **Complex Engineering Problem handout**, Operating Systems, Fall 2026 (`docs/OS_CEP_Fall2026_Problem_Statement.pdf`).
4. **GNU Compiler Collection (gcc).** https://gcc.gnu.org
5. **Ubuntu Linux.** https://ubuntu.com

<div align="right"><a href="#top">Back to top</a></div>

---

## Authors

<div align="center">

| Name | Enrolment number |
|---|:--:|
| **Muhammad Shoaib** | 09-132242-032 |
| **Muhammad Ubaid-ur-Rehman** | 09-132242-035 |
| **Muhammad Ali** | 09-132242-025 |

Computer Engineering, BCE-5A, Bahria University Islamabad
Operating Systems, Complex Engineering Problem, Fall 2026

[![GitHub](https://img.shields.io/badge/GitHub-muhammadshoaib--ce-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/muhammadshoaib-ce)

</div>

---

<div align="center">

This project is academic coursework. The scheduling results come from a simulation of the given workload, not from a production server.

<sub>If this repository helped you, a star is appreciated.</sub>

<a href="#top">Back to top</a>

</div>
