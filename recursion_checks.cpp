#define main recursion_program_main
#include "recursion.cpp"
#undef main

static_assert(digit_sum(2249, 10) == 17);
static_assert(digit_sum(2249, 2) == 5);
#pragma message("PASS task 1: digit sums 17 and 5")

static_assert(array_max(vector<long long>{3, -7, 12, 5, 12, 0}, 0) == 12);
#pragma message("PASS task 2: maximum 12")

static_assert(power_slow(3, 10, 1000) == 49);
static_assert(power_slow(3, 100, 1000) == 1);
static_assert(power_slow(3, 1000, 1000) == 1);
static_assert(power_fast(3, 2249, 1000) == 83);
#pragma message("PASS task 3: modular powers")

static_assert(sequence(20, 0, 1) == 6765);
static_assert(sequence(20, 2, 5) == 42187);
#pragma message("PASS task 4: G(20) = 6765 and 42187")

static_assert(hanoi(4, 'A', 'B', 'C') == 15);
static_assert(hanoi(6, 'A', 'B', 'C') == 63);
#pragma message("PASS task 6: 15 and 63 moves")

static_assert(strings_without_bb(3, "") == 5);
static_assert(strings_without_bb(4, "") == 8);
static_assert(strings_without_bb(5, "") == 13);
#pragma message("PASS task 7: 5, 8 and 13 strings")
