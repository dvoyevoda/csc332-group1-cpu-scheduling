# CSC 332 CPU Scheduling

## Where to start

We’re using one C++ program for all three algorithms. Open the file next to your name, then run `make` from the repo folder with a C++17 compiler installed.

| Who | Algorithm | File to edit | Command |
|---|---|---|---|
| Nicholas | First Come First Served | `fcfs.cpp` | `./scheduler fcfs` |
| Aiman | Non-preemptive Shortest Job First | `sjf.cpp` | `./scheduler sjf` |
| Daniel | Round Robin | `round_robin.cpp` | `./scheduler rr` |

You can run your part while everyone else is still working. The commands use the assignment’s 50-process `input.txt`. To try a smaller file, run something like `./scheduler fcfs sample.txt`. Round Robin runs with time slices of 10, 50, and 100. Once all three are ready, run `./scheduler all` to compare them.

`main.cpp` loads the input and runs the selected algorithm. `scheduler.hpp` defines the types the algorithms share, and `scheduler.cpp` handles input, the event queue, and reports. The Makefile builds those files into the `scheduler` executable.

## What your function needs to do

1. Use `makeArrivalEvents(workload)` to load the arrivals. Read the next event with `top()`, remove it with `pop()`, and add events as you schedule them.
2. Keep your ready queue in your file. The event queue holds future events, while the ready queue holds processes that have arrived and can run.
3. Return a `SimulationResult` with each process’s completion time in input order and the total time spent switching. The shared code handles the stats and printing. Until you return a result, your command will say `implementation pending`.

## Core formulas

These are the formulas used by `writeReport` in [scheduler.cpp](./scheduler.cpp). Service time is the CPU execution time a process needs; completion time is the simulated time when it finishes. Switching time is the total overhead charged by the scheduling algorithm, not useful process execution.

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

**CPU efficiency excludes idle time from its denominator.** Total simulation time includes idle time, including any time before the first arrival. Waiting time includes all time between arrival and completion when a process is not executing, including switching delays. Idle time is derived above for clarity; it is not printed in the report.

For example, a process that arrives at time 3, needs 5 units of service, and finishes at time 12 has turnaround time `12 − 3 = 9` and waiting time `9 − 5 = 4`.

## Timing rules we’re using

These rules are the shared contract for all three algorithms, including those still marked `implementation pending`.

- **Process model:** Simulate one CPU. Each process has one CPU burst and no I/O blocking. FCFS and SJF are non-preemptive; Round Robin may interrupt a process at the end of its time slice.
- **Input order:** Processes must be listed in nondecreasing arrival time, with unique positive IDs, nonnegative arrival times, and positive service times. Equal arrival times are allowed; input position supplies a deterministic tie-breaker.
- **Clock:** Start at zero and advance between events instead of stepping through every time unit. When the CPU is idle, jump to the next event.
- **Context switches:** Charge 2 units for a direct switch between different processes, using `contextSwitchCost` in [scheduler.hpp](./scheduler.hpp). The first dispatch, a dispatch after idle time, and continuing the same process are free.
- **Simultaneous events:** Handle arrivals, completions, timer interrupts, then switch completions. Events at the same time and of the same kind follow input order, not process ID order. This is determined by the `EventKind` declaration order in [scheduler.hpp](./scheduler.hpp) and the `LaterEvent` comparator in [scheduler.cpp](./scheduler.cpp).
- **SJF ties:** Break equal service times by arrival order, using input order when arrival times also match.
- **Round Robin:** Add arrivals at a time-slice boundary to the ready queue before putting the expired process back. Run each slice for the smaller of remaining service time and the quantum. If the process finishes exactly at the quantum, schedule a completion rather than a timer interrupt.

Push your own commits to GitHub. The assignment asks for one commit per function and one per bug fix.
