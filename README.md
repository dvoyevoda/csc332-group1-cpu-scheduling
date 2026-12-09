# CSC 332 CPU Scheduling Simulator

For our CSC 332 final project, we built a C++ simulator for Topic 1, CPU Scheduling Algorithms Comparison. Each run uses the same 50 processes so we can see how the scheduling algorithm affects how long jobs wait and how much time is spent switching between them.

## Scheduling algorithms

| Algorithm | How it works | Team member |
| --- | --- | --- |
| [First Come First Served (FCFS)](fcfs.cpp) | Runs jobs in the order they arrive and lets each one finish. | Nicholas |
| [Shortest Job First (SJF)](sjf.cpp) | Picks the waiting job that needs the least CPU time and lets it finish. | Aiman |
| [Round Robin (RR)](round_robin.cpp) | Gives each job a turn. If a job still needs more time, it goes to the back of the line. | Daniel |

Switching directly from one job to another takes 2 time units. We run Round Robin with time slices of 10, 50, and 100, which gives us five runs to compare.

## Build and run

With a C++17 compiler and `make` installed, run these commands from the project folder.

```sh
make
./scheduler all
```

To run a single algorithm, use `./scheduler fcfs`, `./scheduler sjf`, or `./scheduler rr`. These commands use [input.txt](input.txt) by default. To try a different file, use a command like `./scheduler rr my_input.txt`.

## Input format

The first line gives the number of processes. Each row after that gives the process ID, arrival time, and CPU time needed. The row `1 0 80` means process 1 arrives at time 0 and needs 80 units of CPU time. List the processes in arrival order when using your own input file.

## What the program reports

Each run shows the total time, average waiting time, and CPU efficiency. It also lists each process's CPU time, finish time, and turnaround time. Turnaround time is how long a process takes from arrival to finish.

CPU efficiency shows what percentage of active time the CPU spent running jobs. Active time includes running jobs and switching between them.

## Core formulas

| Metric | Formula |
|---|---|
| Process turnaround time | Completion time − arrival time |
| Process waiting time | Turnaround time − service time |
| Average waiting time | Sum of all process waiting times ÷ process count |
| Total execution time | Sum of all process service times |
| Total switching time | Number of charged context switches × 2 time units |
| Total simulation time | Latest process completion time, measured from time zero |
| Total idle time | Total simulation time − total execution time − total switching time |
| CPU efficiency (%) | 100 × total execution time ÷ (total execution time + total switching time) |

Total simulation time includes idle time, including any time before the first process arrives.
