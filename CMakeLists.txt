cmake_minimum_required(VERSION 3.20)
project(CppCombatFramework LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(combat
 Source/Entity/Character.cpp
 Source/Combat/Combat.cpp
 Source/Skill/Skill.cpp
 Source/Inventory/Inventory.cpp
 Source/Core/MonsterAI.cpp)
target_include_directories(combat PUBLIC Include)
if(MSVC)
 target_compile_options(combat PRIVATE /W4)
else()
 target_compile_options(combat PRIVATE -Wall -Wextra -Wpedantic)
endif()
add_executable(CppCombatFramework main.cpp)
target_link_libraries(CppCombatFramework PRIVATE combat)
enable_testing()
add_executable(combat_tests Tests/CombatTests.cpp)
target_link_libraries(combat_tests PRIVATE combat)
add_test(NAME combat_tests COMMAND combat_tests)
add_executable(pool_benchmark Benchmarks/PoolBenchmark.cpp)
target_link_libraries(pool_benchmark PRIVATE combat)
