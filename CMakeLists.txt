cmake_minimum_required(VERSION 3.20)
project(SaveChristmas LANGUAGES CXX)

add_executable(christmas src/main.cpp src/core/game.cpp src/ui/ui.cpp src/ui/screens.cpp
    src/simulation/actions.cpp src/simulation/events.cpp src/simulation/servers.cpp
    src/utils/messages.cpp src/utils/utils.cpp)
target_compile_features(christmas PRIVATE cxx_std_17)
