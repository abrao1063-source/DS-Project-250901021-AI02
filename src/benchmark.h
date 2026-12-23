#pragma once
#include <chrono>
#include <vector>
#include "star_loader.h"
using namespace std;

// Runs some work and returns the time in milliseconds.
// Very fast work is repeated until minMs has passed; the average is returned.
template <class Work>
double timeMs(Work work, double minMs = 0) {
    auto start = chrono::steady_clock::now();
    double total = 0;
    int runs = 0;
    do {
        work();
        runs++;
        total = chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
    } while (total < minMs);
    return total / runs;
}

// Compares the three structures and saves benchmarks/benchmark.csv
void runBenchmark(const vector<Star>& stars);