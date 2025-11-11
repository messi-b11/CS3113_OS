// Round-robin PCB simulator for CS 3113 Project 1.
// @uthor Messi Banzusabe
// CS 3113 Project 3: Operating systems.
// Reads process definitions from stdin, simulates execution with a fixed
// time quantum, and prints process states at each timer interrupt until
// all processes terminate.

#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <algorithm>
#include <set>

// Process Control Block: tracks scheduling state for a single process.
struct PCB {
    int pid;             // Unique process identifier.
    std::string state;   // Human-readable scheduling state: Ready/Running/Terminated.
    int pc;              // Program counter representing completed work units.
    int total_work;      // Total work units required for completion.

    PCB(int pidValue, int totalWorkValue)
        : pid(pidValue),
          state("Ready"),
          pc(0),
          total_work(totalWorkValue) {}
};

// Print states of all processes, sorted by PID (PROVIDED - DO NOT MODIFY)
void printProcessStates(const std::vector<PCB>& pcbs, int timeSlice) {
    std::cout << "Interrupt " << timeSlice << ":" << std::endl;
    std::vector<PCB> sorted_pcbs = pcbs;
    std::sort(sorted_pcbs.begin(), sorted_pcbs.end(), 
              [](const PCB& a, const PCB& b) { return a.pid < b.pid; });
    for (const PCB& pcb : sorted_pcbs) {
        std::cout << "PID " << pcb.pid << ": " << pcb.state  << ", at pc " << pcb.pc << std::endl;
    }
    std::cout << std::flush;
}

// Drive the round-robin scheduler using the supplied time quantum.
// Maintains a queue of runnable processes, advances PCs, and reports
// states after each interrupt via printProcessStates.
void kernelSimulator(std::vector<PCB>& pcbs, int timeQuantum) {
    if (pcbs.empty() || timeQuantum <= 0) {
        return;
    }

    std::queue<int> readyQueue;
    for (int i = 0; i < static_cast<int>(pcbs.size()); ++i) {
        if (pcbs[i].pc < pcbs[i].total_work) {
            readyQueue.push(i); // Seed queue with processes that still need work.
            pcbs[i].state = "Ready";
        } else {
            pcbs[i].state = "Terminated";
        }
    }

    int interruptCount = 0;
    while (!readyQueue.empty()) {
        int currentIndex = readyQueue.front();
        readyQueue.pop();

        PCB& current = pcbs[currentIndex];
        if (current.pc >= current.total_work) {
            current.state = "Terminated";
            continue;
        }

        int workRemaining = current.total_work - current.pc;
        int workDone = std::min(timeQuantum, workRemaining);
        current.pc += workDone; // Simulate execution for this quantum.

        for (auto& pcb : pcbs) {
            if (pcb.pc >= pcb.total_work) {
                pcb.state = "Terminated";
            } else {
                pcb.state = "Ready";
            }
        }

        if (current.pc >= current.total_work) {
            current.state = "Terminated";
        } else {
            current.state = "Running"; // Current process still active until preemption.
        }

        ++interruptCount;
        printProcessStates(pcbs, interruptCount);

        if (current.pc < current.total_work) {
            readyQueue.push(currentIndex); // Not finished: requeue for future quanta.
        }
    }
}


int main() {
    // Parse process descriptions, build PCBs, then run the scheduler.
    // Read how many process definitions to expect; reject malformed or invalid counts.
    int numProcesses;
    if (!(std::cin >> numProcesses)) {
        std::cerr << "Error: Invalid input for number of processes" << std::endl;
        return 1;
    }
    if (numProcesses <= 0) {
        std::cerr << "Error: Invalid number of processes" << std::endl;
        return 1;
    }
    
    std::vector<PCB> pcbs;
    std::set<int> pids; // Track unique PIDs to enforce constraint from the project spec.
    
    for (int i = 0; i < numProcesses; ++i) {
    for (int i = 0; i < numProcesses; ++i) {
        int pid, work;
        if (!(std::cin >> pid >> work)) {
            std::cerr << "Error: Invalid input format for process data" << std::endl;
            return 1;
        }
        // Validate the workload before constructing the PCB entry.
        if (work <= 0) {
            std::cerr << "Error: Invalid work units for PID " << pid << std::endl;
            return 1;
        }
        // Reject duplicate identifiers so each PCB maps to a unique process.
        if (pids.count(pid) > 0) {
            std::cerr << "Error: Duplicate PID " << pid << " detected" << std::endl;
            return 1;
        }
        pids.insert(pid);
        pcbs.emplace_back(pid, work); // Persist a new PCB seeded with Ready state and zero pc.
    }
    
    int timeQuantum = 2; // Fixed quantum per assignment description.
    kernelSimulator(pcbs, timeQuantum); // Run the round-robin simulation until every PCB terminates.
    
    std::cout << "All processes completed." << std::endl; // Report completion for the driver harness.
    return 0;
}
    return 0;
}