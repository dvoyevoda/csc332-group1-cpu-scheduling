#include "scheduler.hpp"
using namespace std;
optional<SimulationResult> runSjf(const vector<Process>& workload)
{
    Time systemTime = 0;
    EventQueue events = makeArrivalEvents(workload);
    vector<unsigned long> readyQueue;
    SimulationResult result;
    
    int jobsCompleted = 0;
    while (jobsCompleted < workload.size())
    {
        while (!events.empty() && events.top().time <= systemTime)
        {
            Event currentEvent = events.top();
            events.pop();
            if (currentEvent.kind == EventKind::Arrival)
            {
                readyQueue.push_back(currentEvent.processIndex);
            }
            if (readyQueue.empty())
            {
                systemTime = events.top().time;
            }
            else
            {
                unsigned long shortestJobIndex = readyQueue[0];
                int shortestJobPosition = 0;

                for (int i = 1; i < readyQueue.size(); i++)
                {
                    if (workload[readyQueue[i]].serviceTime < workload[shortestJobIndex].serviceTime)
                    {
                        shortestJobIndex = readyQueue[i];
                        shortestJobPosition = i;
                    }
                }

                readyQueue.erase(readyQueue.begin() + shortestJobPosition);
            }
        }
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
 

 */
