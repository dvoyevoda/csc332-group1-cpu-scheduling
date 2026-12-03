# CSC 332 CPU Scheduling

## Build and run

Use a C++17 compiler and Make from the repository root.

```sh
make
./scheduler fcfs
./scheduler sjf
./scheduler rr
./scheduler all
```

The default workload is the 50-process `input.txt` from the assignment. Pass your own file as the second argument, for example `./scheduler rr sample.txt`. Round Robin runs separately with quanta of 10, 50, and 100. Select your algorithm to run it independently. A starter function reports `implementation pending` until it returns a result.

## Algorithm files

| Owner | Algorithm | File | Entry point |
|---|---|---|---|
| Nicholas | First Come First Served | `fcfs.cpp` | `runFcfs(workload)` |
| Aiman | Non-preemptive Shortest Job First | `sjf.cpp` | `runSjf(workload)` |
| Daniel | Round Robin | `round_robin.cpp` | `runRoundRobin(workload, quantum)` |

1. Start with `auto events = makeArrivalEvents(workload);` to enqueue the arrivals. Use `top()` and `pop()` to process events in time order. Add completion events, any switch-completion events, and Round Robin timer interrupts when you schedule them.
2. Keep your ready queue and scheduling decisions inside your algorithm file. The event queue stores future events, and your ready queue stores processes that have already arrived and can run.
3. Return a `SimulationResult` with one completion time per process in input order and the total time charged for context switches. Use the process index from the event to index `workload` and `completionTimes`. The shared reporter calculates and prints the required statistics.

## Shared timing assumptions

- Start the simulation clock at zero. Advance to the next event during idle periods. Total time includes idle periods, and the assignment's CPU efficiency formula uses only execution and switching time.
- Use the shared 2-unit switch cost when handing the CPU directly from one process to a different process. The initial dispatch, dispatch after an idle gap, and continuing the same process carry no switch cost.
- Process arrivals first at a shared timestamp and preserve input order for simultaneous arrivals. For Shortest Job First, break equal service-time ties by arrival order. For Round Robin, enqueue arrivals at an expired slice's timestamp before requeueing the expired process.

Commit each function and each bug fix separately under your own GitHub account, as required by the project instructions.
