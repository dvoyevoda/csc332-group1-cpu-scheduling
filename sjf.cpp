#include "scheduler.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {

Time checkedEndTime(Time start, Time duration) {
    if (start > std::numeric_limits<Time>::max() - duration) {
        throw std::overflow_error("SJF time exceeds supported range");
    }
    return start + duration;
}

} // namespace

std::optional<SimulationResult> runSjf(const std::vector<Process>& workload) {
    EventQueue events = makeArrivalEvents(workload);
    std::vector<std::size_t> readyQueue;
    SimulationResult result;
    result.completionTimes.resize(workload.size());
    bool cpuBusy = false;

    while (!events.empty()) {
        const Time clock = events.top().time;
        std::optional<std::size_t> finishedProcess;

        while (!events.empty() && events.top().time == clock) {
            const Event event = events.top();
            events.pop();

            switch (event.kind) {
                case EventKind::Arrival:
                    readyQueue.push_back(event.processIndex);
                    break;
                case EventKind::Completion:
                    result.completionTimes[event.processIndex] = event.time;
                    finishedProcess = event.processIndex;
                    cpuBusy = false;
                    break;
                case EventKind::SwitchComplete:
                    cpuBusy = false;
                    break;
                case EventKind::TimerInterrupt:
                    break; // Non-preemptive SJF never schedules a timer interrupt.
            }
        }

        if (cpuBusy || readyQueue.empty()) {
            continue;
        }

        if (finishedProcess) {
            // Arrivals during the switch can compete before SJF picks the next job.
            const Time switchEnd = checkedEndTime(clock, contextSwitchCost);
            events.push({switchEnd, EventKind::SwitchComplete, *finishedProcess});
            result.totalSwitchTime += contextSwitchCost;
        } else {
            const auto shortest = std::min_element(
                readyQueue.begin(), readyQueue.end(),
                [&workload](std::size_t left, std::size_t right) {
                    return workload[left].serviceTime < workload[right].serviceTime;
                });
            const std::size_t processIndex = *shortest;
            const Time completion = checkedEndTime(clock, workload[processIndex].serviceTime);
            events.push({completion, EventKind::Completion, processIndex});
            readyQueue.erase(shortest);
        }

        cpuBusy = true;
    }

    return result;
}

/* From my Lab for reference, this will help in the slightly
int shortestjob_index = -1;
    while (jobs_completed < jobs.size())
    {
        shortestjob_index = -1;
        for (int i = 0; i < jobs.size(); i++)
        {
            if (jobs[i].timeofarrival <= systemtime && jobs[i].status == "not completed")
            {
                if (shortestjob_index == -1 || jobs[i].bursttime < jobs[shortestjob_index].bursttime)
                {
                    shortestjob_index = i;
                }
            }
        }
        if (shortestjob_index == -1)
        {
            systemtime++;
        }
        else
        {
            systemtime = executejob(jobs[shortestjob_index], systemtime, jobs[shortestjob_index].timeremaining);
            executionorder.push_back(jobs[shortestjob_index].name);
            jobs_completed++;
        }
    }

*/

/*
 Extra notes v1
 
 time redefined as a long long
 vector of unsigned long because i got an error running it as an int
 EventQueue makes a queue equal to makearrive which fetches the event list (hopefully presorted by arrival)
 Result object created to hold the completion times in a vector
 
 compare system time to time of the top of the queue based on arrival followed by whats in the enum order
 make an event copying the attributes of the top of the queue
 now remove the top after the copy
 check if queue is empty, move to the next time if it is otherwise go to else
 within the ready queue it removes the shortest job
 
 current oddities:
 sjf.cpp:12:26: warning: comparison of integers of different signs: 'int' and 'size_type' (aka 'unsigned long') [-Wsign-compare]
    12 |     while (jobsCompleted < workload.size())
       |            ~~~~~~~~~~~~~ ^ ~~~~~~~~~~~~~~~
 sjf.cpp:32:35: warning: comparison of integers of different signs: 'int' and 'size_type' (aka 'unsigned long') [-Wsign-compare]
    32 |                 for (int i = 1; i < readyQueue.size(); i++)
       |                                 ~ ^ ~~~~~~~~~~~~~~~~~
 2 warnings generated.
 
 fix with changing ints to unsigned long.... tomorrow
 
 ---------------------END OF DAY 1--------------------------------------------------------------------
 
 Extra Notes 2 the second
 
 fixed the unsigned long comparison issues
 implemented the execution time, takes the burst from the workload[shortestJobIndex].serviceTime and adds it to current system time
 then the completion time becomes the system time
 jobs completed +1 and a job has occured
 accounting for the context switch a new variable introduced to see if its the first job in the system in the program or not
 code kept crashing without the resize function because by default its trying to access a vector that doesnt exist
 first execution:
 Total Time: 2419 time units
   Average Waiting Time: 703.64 time units
   CPU Efficiency: 95.95%
   Process 1:
     Service time = 80
     Turnaround time = 1578
   Process 2:
     Service time = 17
     Turnaround time = 17
   Process 3:
     Service time = 40
     Turnaround time = 587
   Process 4:
     Service time = 29
     Turnaround time = 356
   Process 5:
     Service time = 95
     Turnaround time = 1853
   Process 6:
     Service time = 48
     Turnaround time = 948
   Process 7:
     Service time = 22
     Turnaround time = 220
   Process 8:
     Service time = 24
     Turnaround time = 295
   Process 9:
     Service time = 20
     Turnaround time = 33
   Process 10:
     Service time = 60
     Turnaround time = 1116
   Process 11:
     Service time = 42
     Turnaround time = 710
   Process 12:
     Service time = 23
     Turnaround time = 241
   Process 13:
     Service time = 103
     Turnaround time = 2149
   Process 14:
     Service time = 23
     Turnaround time = 264
   Process 15:
     Service time = 95
     Turnaround time = 1938
   Process 16:
     Service time = 105
     Turnaround time = 2248
   Process 17:
     Service time = 41
     Turnaround time = 612
   Process 18:
     Service time = 35
     Turnaround time = 409
   Process 19:
     Service time = 37
     Turnaround time = 448
   Process 20:
     Service time = 5
     Turnaround time = 23
   Process 21:
     Service time = 50
     Turnaround time = 981
   Process 22:
     Service time = 12
     Turnaround time = 51
   Process 23:
     Service time = 47
     Turnaround time = 869
   Process 24:
     Service time = 6
     Turnaround time = 26
   Process 25:
     Service time = 91
     Turnaround time = 1725
   Process 26:
     Service time = 68
     Turnaround time = 1220
   Process 27:
     Service time = 4
     Turnaround time = 12
   Process 28:
     Service time = 17
     Turnaround time = 96
   Process 29:
     Service time = 152
     Turnaround time = 2375
   Process 30:
     Service time = 63
     Turnaround time = 1144
   Process 31:
     Service time = 77
     Turnaround time = 1368
   Process 32:
     Service time = 14
     Turnaround time = 70
   Process 33:
     Service time = 79
     Turnaround time = 1445
   Process 34:
     Service time = 43
     Turnaround time = 754
   Process 35:
     Service time = 13
     Turnaround time = 36
   Process 36:
     Service time = 97
     Turnaround time = 1996
   Process 37:
     Service time = 44
     Turnaround time = 792
   Process 38:
     Service time = 76
     Turnaround time = 1272
   Process 39:
     Service time = 37
     Turnaround time = 439
   Process 40:
     Service time = 87
     Turnaround time = 1599
   Process 41:
     Service time = 18
     Turnaround time = 86
   Process 42:
     Service time = 21
     Turnaround time = 127
   Process 43:
     Service time = 42
     Turnaround time = 687
   Process 44:
     Service time = 11
     Turnaround time = 24
   Process 45:
     Service time = 31
     Turnaround time = 292
   Process 46:
     Service time = 55
     Turnaround time = 954
   Process 47:
     Service time = 41
     Turnaround time = 558
   Process 48:
     Service time = 18
     Turnaround time = 60
   Process 49:
     Service time = 26
     Turnaround time = 112
   Process 50:
     Service time = 37
     Turnaround time = 288
 
 
 BUGS:
 Processes that are short that arrive during the context switch do not get picked first, context switch has to occur before
 picking the next process.
 
 fixed: place the check before picking the value to execute after the context switch occured.
 
 added completion time to output.
 
 

 */
