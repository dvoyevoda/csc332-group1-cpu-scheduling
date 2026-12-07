#include "scheduler.hpp"

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>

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

void dispatchNext(RoundRobinState& state, Time quantum) {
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

void handleEvent(RoundRobinState& state, const Event& event, Time quantum) {
    const std::size_t processIndex = event.processIndex;
    switch (event.kind) {
        case EventKind::Arrival:
            state.readyQueue.push(processIndex);
            return;
        case EventKind::Completion:
            state.result.completionTimes[processIndex] = event.time;
            state.remainingTimes[processIndex] = 0;
            break;
        case EventKind::TimerInterrupt:
            state.readyQueue.push(processIndex);
            state.remainingTimes[processIndex] -= quantum;
            break;
        case EventKind::SwitchComplete:
            scheduleSlice(state.events, processIndex, event.time,
                          state.remainingTimes[processIndex], quantum);
            return;
    }

    // Completion and timer interrupts both end the current slice.
    state.previousProcessIndex = processIndex;
    state.cpuBusy = false;
}

} // namespace

std::optional<SimulationResult> runRoundRobin(const std::vector<Process>& workload, Time quantum) {
    if (quantum <= 0) {
        throw std::invalid_argument("Round Robin quantum must be positive");
    }

    RoundRobinState state;
    state.events = makeArrivalEvents(workload);
    state.result.completionTimes.resize(workload.size());
    state.remainingTimes.reserve(workload.size());
    for (const Process& process : workload) {
        state.remainingTimes.push_back(process.serviceTime);
    }

    while (!state.events.empty()) {
        state.clock = state.events.top().time;
        // Handle every arrival at this timestamp before choosing the next process.
        while (!state.events.empty() && state.events.top().time == state.clock) {
            const Event event = state.events.top();
            state.events.pop();
            handleEvent(state, event, quantum);
        }

        dispatchNext(state, quantum);
        if (!state.cpuBusy) {
            state.previousProcessIndex.reset();
        }
    }

    return std::move(state.result);
}
