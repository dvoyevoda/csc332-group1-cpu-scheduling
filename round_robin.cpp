#include "scheduler.hpp"

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>

namespace {

struct RoundRobinState {
    EventQueue events;
    std::queue<std::size_t> readyQueue;
    std::vector<Time> remainingTimes;
    SimulationResult result;
    Time clock = 0;
    // The CPU is busy during both a slice and a context switch.
    bool cpuBusy = false;
    std::optional<std::size_t> previousProcessIndex;
};

void scheduleSlice(EventQueue& events, std::size_t processIndex,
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

[[maybe_unused]] void dispatchNext(RoundRobinState& state, Time quantum) {
    if (state.cpuBusy || state.readyQueue.empty()) {
        return;
    }

    const std::size_t nextProcessIndex = state.readyQueue.front();
    if (state.previousProcessIndex && *state.previousProcessIndex != nextProcessIndex) {
        if (state.clock > std::numeric_limits<Time>::max() - contextSwitchCost) {
            throw std::overflow_error("Round Robin time exceeds supported range");
        }

        const Time switchEnd = state.clock + contextSwitchCost;
        state.events.push({switchEnd, EventKind::SwitchComplete, nextProcessIndex});
        state.result.totalSwitchTime += contextSwitchCost;
    } else {
        scheduleSlice(state.events, nextProcessIndex, state.clock,
                      state.remainingTimes[nextProcessIndex], quantum);
    }

    state.readyQueue.pop();
    state.cpuBusy = true;
}

} // namespace

std::optional<SimulationResult> runRoundRobin(const std::vector<Process>&, Time) {
    return std::nullopt;
}
