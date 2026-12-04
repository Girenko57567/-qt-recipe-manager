cmake_minimum_required(VERSION 3.10)
project(recipe_app LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

find_package(Qt5 REQUIRED COMPONENTS Widgets Test)
add_executable(recipe_app main.cpp core.hpp)
target_link_libraries(recipe_app Qt5::Widgets)

enable_testing()
add_executable(test_core test.cpp core.hpp)
target_link_libraries(test_core Qt5::Test)
add_test(NAME test_core COMMAND test_core)