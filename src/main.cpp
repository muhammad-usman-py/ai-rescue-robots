#include <iostream>
#include <cstring>
#include <exception>
#include "scenario_loader.h"
#include "simulation.h"

int main(int argc, char* argv[]) {
    if (argc == 1 || (argc == 2 && std::strcmp(argv[1], "--help") == 0)) {
        std::cout << "AI Rescue Robots - Phase 2 starter\n"
                  << "Usage: rescue_sim --help\n"
                  << "       rescue_sim --run <scenario-file>\n"
                  << "Parser and simulation are TODO; --run reports an error until implemented.\n"
                  << "Read docs/FILE_GUIDE.md and docs/IMPLEMENTATION_PLAN.md.\n";
        return 0;
    }
    if (argc != 3 || std::strcmp(argv[1], "--run") != 0) {
        std::cerr << "Invalid arguments. Use --help.\n";
        return 2;
    }
    try {
        rescue::Scenario scenario;
        rescue::ScenarioLoader loader;
        loader.load(argv[2], scenario);
        rescue::Simulation simulation(scenario);
        simulation.run();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
