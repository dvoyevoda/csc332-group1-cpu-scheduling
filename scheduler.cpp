#include "scheduler.hpp"

#include <algorithm>
#include <iomanip>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <unordered_set>

std::vector<Process> readWorkload(std::istream& input) {
    int count;
    if (!(input >> count) || count <= 0) {
        throw std::runtime_error("expected a positive process count");
    }

    std::vector<Process> workload;
    std::unordered_set<int> ids;
    for (int row = 0; row < count; ++row) {
        Process process{};
        if (!(input >> process.id >> process.arrivalTime >> process.serviceTime) ||
            process.id <= 0 || process.arrivalTime < 0 || process.serviceTime <= 0) {
            throw std::runtime_error("invalid process on row " + std::to_string(row + 1));
        }
        if (!ids.insert(process.id).second) {
            throw std::runtime_error("duplicate process ID " + std::to_string(process.id));
        }
        if (!workload.empty() && process.arrivalTime < workload.back().arrivalTime) {
            throw std::runtime_error("processes must be listed in arrival order");
        }
        workload.push_back(process);
    }

    char extra;
    if (input >> extra) {
        throw std::runtime_error("unexpected data after the last process");
    }
    return workload;
}

bool LaterEvent::operator()(const Event& left, const Event& right) const {
    if (left.time != right.time) {
        return left.time > right.time;
    }
    // Arrival comes first in EventKind, so handle it before other events at this time.
    if (left.kind != right.kind) {
        return left.kind > right.kind;
    }
    return left.processIndex > right.processIndex;
}

EventQueue makeArrivalEvents(const std::vector<Process>& workload) {
    EventQueue events;
    for (std::size_t i = 0; i < workload.size(); ++i) {
        events.push({workload[i].arrivalTime, EventKind::Arrival, i});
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
    long double executionTime = 0;
    long double totalWaitingTime = 0;
    for (std::size_t i = 0; i < workload.size(); ++i) {
        const Process& process = workload[i];
        Time completionTime = result.completionTimes[i];
        if (completionTime < process.arrivalTime ||
            completionTime - process.arrivalTime < process.serviceTime) {
            throw std::runtime_error("invalid completion time for process " +
                                     std::to_string(process.id));
        }
        totalTime = std::max(totalTime, completionTime);
        executionTime += process.serviceTime;
        Time turnaroundTime = completionTime - process.arrivalTime;
        totalWaitingTime += turnaroundTime - process.serviceTime;
    }

    long double busyTime = executionTime + result.totalSwitchTime;
    if (busyTime > totalTime) {
        throw std::runtime_error("execution and switching time exceed the simulation time");
    }

    long double averageWaitingTime = totalWaitingTime / workload.size();
    long double cpuEfficiency = 100 * executionTime / busyTime;
    output << std::fixed << std::setprecision(2)
           << "  Total Time: " << totalTime << " time units\n"
           << "  Average Waiting Time: " << averageWaitingTime << " time units\n"
           << "  CPU Efficiency: " << cpuEfficiency << "%\n";
    for (std::size_t i = 0; i < workload.size(); ++i) {
        const Process& process = workload[i];
        output << "  Process " << process.id << ":\n"
               << "    Service time = " << process.serviceTime << '\n'
               << "    Turnaround time = " << result.completionTimes[i] - process.arrivalTime
               << '\n';
    }
}
