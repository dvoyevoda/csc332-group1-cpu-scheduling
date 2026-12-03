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

enum class EventKind {
    Arrival,
    Completion,
    TimerInterrupt,
    SwitchComplete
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
    // Indexed by the position in the original workload.
    std::vector<Time> completionTimes;
    Time totalSwitchTime = 0;
};

std::vector<Process> readWorkload(std::istream& input);
EventQueue makeArrivalEvents(const std::vector<Process>& workload);
void writeReport(std::ostream& output, const std::vector<Process>& workload,
                 const SimulationResult& result);

std::optional<SimulationResult> runFcfs(const std::vector<Process>& workload);
std::optional<SimulationResult> runSjf(const std::vector<Process>& workload);
std::optional<SimulationResult> runRoundRobin(const std::vector<Process>& workload,
                                             Time quantum);

#endif
