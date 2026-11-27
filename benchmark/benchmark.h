#pragma once

#include "sort_interface.h"
#include "forward_list_sort_interface.h"

#include <vector>
#include <cstddef>
#include <functional>
#include <string>

struct BenchmarkResult
{
    std::string dataset;
    std::size_t size;
    std::string method;
    long long timeUs;

    bool valid() const { return timeUs >= 0; }

    std::string toLine() const;
};

struct BenchmarkSummary
{
    std::size_t total = 0;
    std::size_t invalid = 0;
};

BenchmarkResult runBenchmark(
    const std::string &method,
    SortFunction sort,
    const Node *input,
    const std::string &dataset,
    int repeats = 1);

BenchmarkResult runForwardListBenchmark(
    const std::string &method,
    ForwardListSortFunction sort,
    const std::vector<int> &input,
    const std::string &dataset,
    int repeats = 1);

BenchmarkSummary runAllBenchmarks(
    const std::string &dataRoot,
    int repeats,
    const std::function<void(const std::string &)> &onResult = nullptr);