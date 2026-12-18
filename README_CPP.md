# Recursion assignment in C++

The C++20 solution uses recursive functions and counts runtime calls.
The parameters for this assignment are x = 2249 and v = 9.

## Build and run with MSVC

Open a Visual Studio Developer Command Prompt in this folder.

    cl /EHsc /std:c++20 recursion.cpp
    recursion.exe

Select a task and enter its input when prompted. Task 2 takes the array
size followed by its elements. Task 5 is a manual trace.

## Compile-time checks

    cl /EHsc /std:c++20 /constexpr:depth2048 /constexpr:steps10000000 /c recursion_checks.cpp

Successful compilation evaluates the static assertions. The compiler
prints a PASS message for each group of checks.
