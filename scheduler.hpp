#ifndef CSC332_SCHEDULER_HPP
#define CSC332_SCHEDULER_HPP

#include <cstddef>
#include <iosfwd>
#include <optional>
#include <queue>
#include <vector>

using Time = long long;
constexpr Time contextSwitchCost = 2;

struct Process {
    int id;
    Time arrivalTime;
    Time serviceTime;
};

// For events at the same time, the queue uses this order before comparing process indexes.
enum class EventKind {
    Arrival,        // 0
    Completion,     // 1
    TimerInterrupt, // 2
    SwitchComplete  // 3
};

struct Event {
    Time time;
    EventKind kind;
    std::size_t processIndex;
};

struct LaterEvent {
    bool operator()(const Event& left, const Event& right) const;
};

using EventQueue = std::priority_queue<Event, std::vector<Event>, LaterEvent>;

struct SimulationResult {
    // Store each completion time at the same index as its process in the workload.
    std::vector<Time> completionTimes;
    Time totalSwitchTime = 0;
};

std::vector<Process> readWorkload(std::istream& input);
EventQueue makeArrivalEvents(const std::vector<Process>& workload);
void writeReport(std::ostream& output, const std::vector<Process>& workload,
                 const SimulationResult& result);

// Return std::nullopt while an algorithm is unfinished.
std::optional<SimulationResult> runFcfs(const std::vector<Process>& workload);
std::optional<SimulationResult> runSjf(const std::vector<Process>& workload);
std::optional<SimulationResult> runRoundRobin(const std::vector<Process>& workload,
                                             Time quantum);

#endif
