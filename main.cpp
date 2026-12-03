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

bool showResult(const std::string& name, const std::vector<Process>& workload,
                const std::optional<SimulationResult>& result) {
    if (!result) {
        std::cerr << name << ": implementation pending\n";
        return false;
    }
    std::cout << name << ":\n";
    writeReport(std::cout, workload, *result);
    std::cout << '\n';
    return true;
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string algorithm = argc > 1 ? argv[1] : "all";
    if (argc == 2 && algorithm == "--help") {
        printUsage(std::cout);
        return 0;
    }
    if (argc > 3 || (algorithm != "all" && algorithm != "fcfs" &&
                     algorithm != "sjf" && algorithm != "rr")) {
        printUsage(std::cerr);
        return 1;
    }

    try {
        const std::string path = argc == 3 ? argv[2] : "input.txt";
        std::ifstream input(path);
        if (!input) {
            throw std::runtime_error("could not open " + path);
        }
        const auto workload = readWorkload(input);
        bool complete = true;
        if (algorithm == "all" || algorithm == "fcfs") {
            complete &= showResult("First Come First Served (FCFS)", workload, runFcfs(workload));
        }
        if (algorithm == "all" || algorithm == "sjf") {
            complete &= showResult("Shortest Job First (SJF) (non-preemptive)",
                                   workload, runSjf(workload));
        }
        if (algorithm == "all" || algorithm == "rr") {
            for (Time quantum : {10, 50, 100}) {
                const std::string name = "Round Robin (RR) — Quantum = " + std::to_string(quantum);
                complete &= showResult(name, workload, runRoundRobin(workload, quantum));
            }
        }
        return complete ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
