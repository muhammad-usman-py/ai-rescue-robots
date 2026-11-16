cmake_minimum_required(VERSION 3.16)
project(AIRescueRobots LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(rescue_sim
    src/main.cpp src/environment.cpp src/robot.cpp src/rescue_request.cpp
    src/scenario.cpp src/scenario_loader.cpp src/pending_queue.cpp
    src/pathfinder.cpp src/dispatcher.cpp src/simulation.cpp
    src/event_logger.cpp src/statistics.cpp)
if(MSVC)
    target_compile_options(rescue_sim PRIVATE /W4 /permissive-)
else()
    target_compile_options(rescue_sim PRIVATE -Wall -Wextra -Wpedantic)
endif()
enable_testing()
add_test(NAME starter_help COMMAND rescue_sim --help)
set_tests_properties(starter_help PROPERTIES PASS_REGULAR_EXPRESSION "Phase 2 starter")
