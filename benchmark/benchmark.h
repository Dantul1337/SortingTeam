#pragma once

#include <cstddef>
#include <functional>
#include <string>

struct BenchmarkSummary
{
    std::size_t total = 0;
    std::size_t invalid = 0;
    std::size_t notImplemented = 0;
};

BenchmarkSummary runAllBenchmarks(
    const std::string &dataRoot,
    int repeats,
    const std::function<void(const std::string &)> &onResult = nullptr);