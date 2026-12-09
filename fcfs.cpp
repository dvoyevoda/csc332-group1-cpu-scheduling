#include "scheduler.hpp"
#include <queue>


using namespace std;



std::optional<SimulationResult> runFcfs(const std::vector<Process>& workload)
{
    EventQueue events = makeArrivalEvents(workload);
    std::queue<std::size_t> readyQueue;
    SimulationResult result;
    result.completionTimes.resize(workload.size());

    //Simulation time
    Time currentTime = 0;
    bool running = false;
    bool switching = false;

    //Process start & completion event scheduling 
    auto startProcess = [&](std::size_t index) {

        running = true;
        events.push({
            currentTime + workload[index].serviceTime, EventKind::Completion, index

            });
        };


    //Processes all events until completion
     while (!events.empty()) {
        Event event = events.top();
        events.pop();

        //Updates simulation clock to new event time
        currentTime = event.time; 


        //Adds new processes to the ready queue
        if (event.kind == EventKind::Arrival) {
            readyQueue.push(event.processIndex);
        }

        // Record completion time
        else if (event.kind == EventKind::Completion) {

            result.completionTimes[event.processIndex] = currentTime;
            running = false;

            //Adds time needed to switch to next process
            if (!readyQueue.empty()) {
                std::size_t nextProcess = readyQueue.front();
                readyQueue.pop();

                result.totalSwitchTime += contextSwitchCost;
                switching = true;

                events.push({
                    currentTime + contextSwitchCost, EventKind::SwitchComplete, nextProcess

                    });
            }

        }
        // Start processs after switch finishes 
        else if (event.kind == EventKind::SwitchComplete) {
            switching = false;
            startProcess(event.processIndex);


        }
        //start next process if simple is idle
        if (!running && !switching && !readyQueue.empty()) {
            std::size_t index = readyQueue.front();
            readyQueue.pop();
            startProcess(index);

        }


     }
        return result;
}
