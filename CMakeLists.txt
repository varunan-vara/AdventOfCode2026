cmake_minimum_required(VERSION 3.19)
project(AoC2026 LANGUAGES CXX)

# Lets editors see the AOC_* definitions each challenge is compiled with
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(AoCUtils
    GIT_REPOSITORY https://github.com/varunan-vara/AdventofCodeTemplate.git
    GIT_TAG v1.1.1
)
FetchContent_MakeAvailable(AoCUtils)

# Optimized by default: unoptimized builds make run times and benchmarks meaningless
if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Every folder in Challenges/ is a challenge. A new folder gets its files from the library's template
aoc_add_challenges(Challenges)
