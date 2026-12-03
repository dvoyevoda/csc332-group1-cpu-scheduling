#include "scheduler.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void printUsage(std::ostream& output) {
    output << "Usage: ./scheduler [all|fcfs|sjf|rr] [input.txt]\n";
}

bool printResult(const std::string& title, const std::vector<Process>& workload,
                 const std::optional<SimulationResult>& result) {
    if (!result.has_value()) {
        std::cerr << title << ": implementation pending\n";
        return false;
    }
    std::cout << title << ":\n";
    writeReport(std::cout, workload, *result);
    std::cout << '\n';
    return true;
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string selectedAlgorithm = argc > 1 ? argv[1] : "all";
    if (argc == 2 && selectedAlgorithm == "--help") {
        printUsage(std::cout);
        return 0;
    }
    const bool runAll = selectedAlgorithm == "all";
    const bool validAlgorithm = runAll || selectedAlgorithm == "fcfs" ||
                                selectedAlgorithm == "sjf" || selectedAlgorithm == "rr";
    if (argc > 3 || !validAlgorithm) {
        printUsage(std::cerr);
        return 1;
    }

    try {
        const std::string inputPath = argc == 3 ? argv[2] : "input.txt";
        std::ifstream input(inputPath);
        if (!input) {
            throw std::runtime_error("could not open " + inputPath);
        }
        const auto workload = readWorkload(input);
        bool allRunsComplete = true;
        if (runAll || selectedAlgorithm == "fcfs") {
            const auto result = runFcfs(workload);
            if (!printResult("First Come First Served (FCFS)", workload, result)) {
                allRunsComplete = false;
            }
        }
        if (runAll || selectedAlgorithm == "sjf") {
            const auto result = runSjf(workload);
            if (!printResult("Shortest Job First (SJF) (non-preemptive)", workload, result)) {
                allRunsComplete = false;
            }
        }
        if (runAll || selectedAlgorithm == "rr") {
            constexpr Time roundRobinQuanta[] = {10, 50, 100};
            for (Time quantum : roundRobinQuanta) {
                const auto result = runRoundRobin(workload, quantum);
                const std::string title = "Round Robin (RR) — Quantum = " + std::to_string(quantum);
                if (!printResult(title, workload, result)) {
                    allRunsComplete = false;
                }
            }
        }
        return allRunsComplete ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
