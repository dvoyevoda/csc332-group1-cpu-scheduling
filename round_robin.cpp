#include "scheduler.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {

[[maybe_unused]] void scheduleSlice(EventQueue& events, std::size_t processIndex,
                                    Time startTime, Time remainingTime, Time quantum) {
    const Time sliceLength = std::min(remainingTime, quantum);
    if (startTime > std::numeric_limits<Time>::max() - sliceLength) {
        throw std::overflow_error("Round Robin time exceeds supported range");
    }

    const Time endTime = startTime + sliceLength;
    if (remainingTime <= quantum) {
        events.push({endTime, EventKind::Completion, processIndex});
    } else {
        events.push({endTime, EventKind::TimerInterrupt, processIndex});
    }
}

} // namespace

std::optional<SimulationResult> runRoundRobin(const std::vector<Process>&, Time) {
    return std::nullopt;
}
