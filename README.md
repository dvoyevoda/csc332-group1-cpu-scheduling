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

## Timing rules we’re using

- Start the clock at zero and jump to the next event when the CPU is idle. Idle time counts toward total time. CPU efficiency uses execution time and switching time.
- Charge 2 units for a direct switch between different processes. The first dispatch, a dispatch after idle time, and continuing the same process are free.
- When events happen at the same time, the queue handles arrivals, completions, timer interrupts, then switch completions. Events of the same kind follow input order. For Shortest Job First, break equal service times by arrival order. For Round Robin, add new arrivals to the ready queue before putting the expired process back.

Push your own commits to GitHub. The assignment asks for one commit per function and one per bug fix.
