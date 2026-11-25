#include "scenario_loader.h"
#include "simulation.h"
#include "statistics.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <chrono>
#include <filesystem>
#include <stdexcept>

void help() {
    std::cout << "AI Rescue Robots - C++17 disaster-response simulator\n"
              << "Usage: rescue_sim --run FILE [--output PREFIX]\n"
              << "       rescue_sim --interactive FILE [--output PREFIX]\n"
              << "       rescue_sim --validate FILE\n"
              << "       rescue_sim --help\n"
              << "Outputs: PREFIX_events.csv, PREFIX_summary.csv, PREFIX_state.txt\n"
              << "Default prefix: output/run. Interactive commands: step, run, state, quit.\n";
}

void outputPath(char* dest, std::size_t cap, const char* prefix, const char* suffix) {
    int n = std::snprintf(dest, cap, "%s%s", prefix, suffix);
    if (n < 0 || static_cast<std::size_t>(n) >= cap) {
        throw std::runtime_error("Output path too long");
    }
}

int main(int argc, char* argv[]) {
    if (argc == 1 || (argc == 2 && std::strcmp(argv[1], "--help") == 0)) {
        help();
        return 0;
    }

    bool run = argc >= 3 && std::strcmp(argv[1], "--run") == 0;
    bool interactive = argc >= 3 && std::strcmp(argv[1], "--interactive") == 0;
    bool validate = argc == 3 && std::strcmp(argv[1], "--validate") == 0;

    if ((!run && !interactive && !validate) ||
        ((run || interactive) && argc != 3 && !(argc == 5 && std::strcmp(argv[3], "--output") == 0))) {
        std::cerr << "Invalid arguments. Use --help.\n";
        return 2;
    }

    try {
        Scenario scenario;
        ScenarioLoader().load(argv[2], scenario);

        if (validate) {
            std::cout << "VALID " << scenario.name << ": " << scenario.environment.locations.size()
                      << " locations, " << scenario.environment.connections.size() << " roads, "
                      << scenario.robots.size() << " robots, " << scenario.requests.size() << " requests, "
                      << scenario.events.size() << " events\n";
            return 0;
        }

        const char* prefix = argc == 5 ? argv[4] : "output/run";
        char logPath[2048], summaryPath[2048], statePath[2048];
        outputPath(logPath, sizeof(logPath), prefix, "_events.csv");
        outputPath(summaryPath, sizeof(summaryPath), prefix, "_summary.csv");
        outputPath(statePath, sizeof(statePath), prefix, "_state.txt");

        const char* outputPaths[] = {logPath, summaryPath, statePath};
        for (const char* p : outputPaths) {
            if (std::filesystem::weakly_canonical(p) == std::filesystem::weakly_canonical(argv[2])) {
                throw std::runtime_error("Output path would overwrite the input scenario");
            }
        }

        auto parent = std::filesystem::path(logPath).parent_path();
        if (!parent.empty()) {
            std::filesystem::create_directories(parent);
        }

        Simulation simulation(scenario);
        simulation.openLog(logPath);
        double elapsed = 0;

        if (run) {
            auto start = std::chrono::steady_clock::now();
            simulation.run();
            elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        } else {
            char command[64];
            std::cout << "Commands: step, run, state, quit\n";
            while (true) {
                std::cout << "rescue> ";
                if (!std::cin.getline(command, sizeof(command))) {
                    break;
                }
                if (std::strcmp(command, "quit") == 0) {
                    break;
                }
                if (std::strcmp(command, "state") == 0) {
                    simulation.printState(std::cout);
                    continue;
                }

                auto start = std::chrono::steady_clock::now();
                if (std::strcmp(command, "step") == 0) {
                    if (!simulation.step()) {
                        std::cout << "Horizon already reached.\n";
                    }
                    Statistics().printSummary(scenario, simulation.ticks(), std::cout);
                } else if (std::strcmp(command, "run") == 0) {
                    simulation.run();
                } else {
                    std::cout << "Use step, run, state, or quit.\n";
                }
                elapsed += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            }
        }

        simulation.flush();
        Statistics().writeSummary(scenario, simulation.ticks(), elapsed, summaryPath);

        std::ofstream state(statePath);
        if (!state) {
            throw std::runtime_error("Cannot open state file");
        }
        simulation.printState(state);
        state.flush();
        if (!state) {
            throw std::runtime_error("State file write failed");
        }

        Statistics().printSummary(scenario, simulation.ticks(), std::cout);
        std::cout << "Saved: " << logPath << ", " << summaryPath << ", " << statePath << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}