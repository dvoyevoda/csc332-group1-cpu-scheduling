#include "scheduler.hpp"

#include <algorithm>
#include <iomanip>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <unordered_set>

std::vector<Process> readWorkload(std::istream& input) {
    // Check if valid processes
    int processCount;
    if (!(input >> processCount) || processCount <= 0) {
        throw std::runtime_error("expected a positive process count");
    }

    std::vector<Process> workload;
    std::unordered_set<int> processIds;

    // read and validate each process
    for (int row = 0; row < processCount; ++row) {
        Process process{};
        input >> process.id >> process.arrivalTime >> process.serviceTime;
        if (!input || process.id <= 0 || process.arrivalTime < 0 || process.serviceTime <= 0) {
            throw std::runtime_error("invalid process on row " + std::to_string(row + 1));
        }
        const bool newProcessId = processIds.insert(process.id).second;
        if (!newProcessId) {
            throw std::runtime_error("duplicate process ID " + std::to_string(process.id));
        }
        if (!workload.empty() && process.arrivalTime < workload.back().arrivalTime) {
            throw std::runtime_error("processes must be listed in arrival order");
        }
        workload.push_back(process);
    }

    // reject extra data and return
    char extraInput;
    if (input >> extraInput) {
        throw std::runtime_error("unexpected data after the last process");
    }
    return workload;
}

bool LaterEvent::operator()(const Event& left, const Event& right) const {
    // Returning true gives left lower priority, so earlier events come out first.
    if (left.time != right.time) {
        return left.time > right.time;
    }
    if (left.kind != right.kind) {
        return left.kind > right.kind;
    }
    return left.processIndex > right.processIndex;
}

EventQueue makeArrivalEvents(const std::vector<Process>& workload) {
    EventQueue events;
    for (std::size_t processIndex = 0; processIndex < workload.size(); ++processIndex) {
        const Process& process = workload[processIndex];
        events.push({process.arrivalTime, EventKind::Arrival, processIndex});
    }
    return events;
}

void writeReport(std::ostream& output, const std::vector<Process>& workload,
                 const SimulationResult& result) {
    if (workload.empty() || result.completionTimes.size() != workload.size() ||
        result.totalSwitchTime < 0) {
        throw std::runtime_error("invalid simulation result");
    }

    Time totalTime = 0;
    long double totalExecutionTime = 0;
    long double totalWaitingTime = 0;
    long double totalTurnaroundTime = 0;
    for (std::size_t processIndex = 0; processIndex < workload.size(); ++processIndex) {
        const Process& process = workload[processIndex];
        const Time completionTime = result.completionTimes[processIndex];
        if (completionTime < process.arrivalTime ||
            completionTime - process.arrivalTime < process.serviceTime) {
            throw std::runtime_error("invalid completion time for process " +
                                     std::to_string(process.id));
        }
        totalTime = std::max(totalTime, completionTime);
        totalExecutionTime += process.serviceTime;
        const Time turnaroundTime = completionTime - process.arrivalTime;
        totalTurnaroundTime += turnaroundTime;
        totalWaitingTime += turnaroundTime - process.serviceTime;
    }

    const long double executionAndSwitchTime = totalExecutionTime + result.totalSwitchTime;
    if (executionAndSwitchTime > totalTime) {
        throw std::runtime_error("execution and switching time exceed the simulation time");
    }

    const long double averageWaitingTime = totalWaitingTime / workload.size();
    // Idle time counts toward total time. Efficiency only uses execution and switching time.
    const long double cpuEfficiency = 100 * totalExecutionTime / executionAndSwitchTime;
    const long double averageTurnaroundTime = totalTurnaroundTime / workload.size();
    output << std::fixed << std::setprecision(2)
           << "  Total Time: " << totalTime << " time units\n"
           << "  Average Waiting Time: " << averageWaitingTime << " time units\n"
           << "  CPU Efficiency: " << cpuEfficiency << "%\n"
           << "  Average Turnaround Time: " << averageTurnaroundTime << " time units\n";
    for (std::size_t processIndex = 0; processIndex < workload.size(); ++processIndex) {
        const Process& process = workload[processIndex];
        const Time turnaroundTime = result.completionTimes[processIndex] - process.arrivalTime;
        output << "  Process " << process.id << ":\n"
               << "    Service time = " << process.serviceTime << '\n'
               << "    Turnaround time = " << turnaroundTime << '\n'
               << "    Completion time = " << result.completionTimes[processIndex]<< '\n';
    }
}
