================================================================================
   OPERATING SYSTEMS - COMPLEX ENGINEERING PROBLEM (CEP)
   Fall 2026
================================================================================

PROJECT TITLE
--------------------------------------------------------------------------------
   Design and Evaluation of an Efficient CPU Scheduling Strategy
   for a University Computing Server


GROUP MEMBERS
--------------------------------------------------------------------------------
   S.No   Name                           Enrollment No.
   ----   ----------------------------   --------------
    1     Muhammad Shoaib                09-132242-032


   Class       : BCE-5A
   Department  : Computer Engineering
   University  : Bahria University, Islamabad Campus
   Submitted   : December 2026


ABOUT THE PROJECT
--------------------------------------------------------------------------------
   A university computing server runs five services at the same time. The CEP
   asks us to analyse this workload and design a better CPU scheduling strategy.

   Given workload (total CPU burst = 31 ms):

      Process   Service               Arrival   Burst   Priority
      -------   -------------------   -------   -----   --------
      P1        Student Portal           0        8        2
      P2        Examination System       1        4        1
      P3        Research Simulation      2       10        4
      P4        Data Analysis            3        6        3
      P5        File Processing          4        3        2

      (A smaller priority number means a higher priority.)

   Work done:

      Task 1 : Selected Preemptive Priority Scheduling and Round Robin
               (time quantum = 2 ms) out of FCFS, SJF, Priority and RR.
      Task 2 : Built Gantt charts and calculated CT, TAT, WT and RT.
      Task 3 : Compared the averages and picked the more suitable algorithm.
      Task 4 : Proposed a three-level Multilevel Feedback Queue (MLFQ) with
               Round Robin inside each queue and aging to stop starvation.

   Every schedule was first worked out by hand, then checked with the three
   C programs in the src folder. The programs were run on Ubuntu Linux and the
   terminal screenshots are kept in assets/terminal.


FOLDER STRUCTURE
--------------------------------------------------------------------------------
   OPERATING SYSTEM CEP
   |
   +---assets
   |   +---charts            12 figures used in the report
   |   |       Figure 1  fig_sched_flow.png            CPU scheduling flow
   |   |       Figure 2  Gantt Preemptive Priority.png Gantt chart (Priority)
   |   |       Figure 3  tl_priority.png               process timeline (Priority)
   |   |       Figure 4  rr_queue.png                  Round Robin ready queue
   |   |       Figure 5  Gantt Round Robin q2.png      Gantt chart (RR, q = 2 ms)
   |   |       Figure 6  tl_rr_q2.png                  process timeline (RR)
   |   |       Figure 7  Average WT TAT RT Comparison.png  average comparison
   |   |       Figure 8  mlfq_arch.png                 three-level MLFQ design
   |   |       Figure 9  MLFQ Flowchart.png            scheduler flowchart
   |   |       Figure 10 Gantt Proposed MLFQ.png       Gantt chart (proposed)
   |   |       Figure 11 tl_proposed.png               process timeline (proposed)
   |   |       Figure 12 per_process_cmp.png           per process WT and RT
   |   |
   |   \---terminal          20 Ubuntu screenshots (Appendix B of the report)
   |           01 to 05     source files in nano, gcc version, compilation
   |           06 to 08     ./priority   event log, Gantt chart, results
   |           09 to 11     ./rr         event log, Gantt chart, results (q = 2)
   |           12 to 14     ./mlfq       event log, Gantt chart, results
   |           15 to 17     ./rr 4       quantum check (q = 4 ms)
   |           18 to 20     ./rr 8       quantum check (q = 8 ms)
   |
   +---docs
   |       OS_CEP_CPU_Scheduling_Final_Report.docx   final report (editable)
   |       OS_CEP_CPU_Scheduling_Final_Report.pdf    final report (print copy)
   |       OS_CEP_fALL2026.docx.pdf                  original CEP handout
   |
   +---src
   |       priority.c    Preemptive Priority Scheduling
   |       rr.c          Round Robin Scheduling (quantum given on command line)
   |       mlfq.c        Proposed MLFQ with Round Robin and aging
   |
   \---readme.txt        this file


HOW TO RUN THE PROGRAMS ON UBUNTU
--------------------------------------------------------------------------------
   Requirements : Ubuntu Linux with gcc installed.
                  Check with:   gcc --version
                  If gcc is missing: sudo apt update && sudo apt install build-essential

   STEP 1. Open the terminal.
           Press Ctrl + Alt + T


   STEP 2. Get the three C files into a folder and go into that folder.

           There are two ways. Both end with the same three files in one
           folder. Use whichever suits the lab machine.


           METHOD A : type the code yourself in nano
                      (this is the method shown in Appendix A.1 of the report
                      and in the terminal screenshots)

               mkdir ~/os_cep && cd ~/os_cep

               nano priority.c      (paste the code, Ctrl+O, Enter, Ctrl+X)
               nano rr.c            (paste the code, Ctrl+O, Enter, Ctrl+X)
               nano mlfq.c          (paste the code, Ctrl+O, Enter, Ctrl+X)

               The code of all three files is printed in Appendix A of the
               report, and the same files are in the src folder of this project.

               mkdir makes a new folder called os_cep in the home directory.
               cd goes into it. The && just runs both commands one after
               the other.


           METHOD B : use the src folder of this project directly
                      (if the project folder is already on the Ubuntu machine)

               The folder name has spaces in it, so put it inside quotes.

               If the project folder is on the Ubuntu Desktop:

                   cd ~/Desktop/"OPERATING SYSTEM CEP"/src

               If you are not sure where it is, go step by step:

                   cd ~
                   ls
                   cd Desktop
                   ls
                   cd "OPERATING SYSTEM CEP"
                   cd src

               If the folder is on Windows and shared with a VMware virtual
               machine:

                   cd /mnt/hgfs/"OPERATING SYSTEM CEP"/src


           With either method, check that you are in the right place before
           compiling:

               pwd                  shows the folder you are in
               ls                   must list:  mlfq.c   priority.c   rr.c


   STEP 3. Compile the three programs.

               gcc priority.c -o priority
               gcc rr.c -o rr
               gcc mlfq.c -o mlfq

           No errors and no warnings should appear.
           To compile with full warnings turned on:

               gcc -Wall -Wextra priority.c -o priority


   STEP 4. Run the programs.

               ./priority            Preemptive Priority Scheduling
               ./rr                  Round Robin, q = 2 ms (the report case)
               ./mlfq                Proposed MLFQ with aging

           Extra quantum checks for Round Robin:

               ./rr 4                Round Robin with q = 4 ms
               ./rr 8                Round Robin with q = 8 ms


   STEP 5. (Optional) Save the output to text files.

               ./priority | tee priority_output.txt
               ./rr       | tee rr_output.txt
               ./mlfq     | tee mlfq_output.txt
               ./rr 4     | tee rr_q4_output.txt
               ./rr 8     | tee rr_q8_output.txt

           The output is long. To read it one screen at a time:

               ./mlfq | less

           Press the space bar to scroll and q to quit.


   To open or edit a program in the terminal:

               nano priority.c

           Save with Ctrl + O, then Enter. Exit with Ctrl + X.


   To clean the compiled files later:

               rm -f priority rr mlfq


WHAT EACH PROGRAM PRINTS
--------------------------------------------------------------------------------
   Every program prints the same five parts:

      1. Event log            arrivals, preemptions, quantum ends, completions
      2. Gantt chart data     start time, end time and duration of each block
      3. Gantt chart          drawn with text characters
      4. Results table        AT, BT, Priority, Start, CT, TAT, WT, RT
      5. Summary              averages, throughput, CPU utilization and the
                              number of context switches

   rr.c also prints the longest wait for a next CPU turn and compares it with
   the lecture bound (n - 1) * q.


EXPECTED RESULTS (these must match the report)
--------------------------------------------------------------------------------
   Program       Avg WT     Avg TAT    Avg RT    Context switches
   -----------   --------   --------   -------   ----------------
   ./priority     8.60 ms   14.80 ms   7.80 ms          5
   ./rr          15.40 ms   21.60 ms   2.80 ms         14
   ./mlfq        10.20 ms   16.40 ms   6.60 ms          8
   ./rr 4        13.80 ms   20.00 ms   6.00 ms          8
   ./rr 8        13.00 ms   19.20 ms  11.20 ms          5

   CPU utilization is 100 percent in every case and throughput is
   5 processes / 31 ms = 0.161 processes per ms.

   A quick check that always holds:
      average TAT - average WT = average burst time = 31 / 5 = 6.2 ms


ASSUMPTIONS USED
--------------------------------------------------------------------------------
   1. Round Robin time quantum q = 2 ms (q = 4 ms and q = 8 ms also checked).
   2. Priority Scheduling is preemptive.
   3. Context switch time is taken as 0 ms. Switches are counted separately.
   4. Equal priority is broken by the earlier arrival time.
   5. In Round Robin a new arrival joins the queue before the preempted process.
   6. Each process has one CPU burst, no I/O, and the server has a single core.
   7. The handout shows 20 marks while the four tasks total 16, so the remaining
      4 marks are assumed to be for the report itself.
   8. All scheduling decisions are taken on whole milliseconds.


NOTE
--------------------------------------------------------------------------------
   The proposed MLFQ design is shown as a worked example on the given workload
   and was verified by hand and by the C program. It was not tested on a real
   server.

================================================================================
