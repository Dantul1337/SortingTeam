#include "benchmark.h"

#include "data_loader.h"
#include "linked_list.h"
#include "registry.h"

#include <algorithm>
#include <chrono>
#include <forward_list>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

static std::vector<int> listToVector(
    const Node *head,
    std::size_t limit,
    bool &tooLong)
{
    std::vector<int> values;
    values.reserve(limit);
    tooLong = false;

    while (head != nullptr)
    {
        if (values.size() == limit)
        {
            tooLong = true;
            break;
        }

        values.push_back(head->data);
        head = head->next;
    }

    return values;
}

static double runNodeSort(
    SortFunction sort,
    const Node *input,
    const std::vector<int> &expected,
    int repeats)
{
    std::vector<double> times;

    for (int i = 0; i < std::max(repeats, 1); ++i)
    {
        Node *work = copyList(input);

        const auto start = std::chrono::steady_clock::now();
        sort(work);
        const auto stop = std::chrono::steady_clock::now();

        const double timeUs =
            std::chrono::duration<double, std::micro>(
                stop - start)
                .count();

        bool tooLong = false;

        const std::vector<int> actual =
            listToVector(work, expected.size(), tooLong);

        const bool valid = !tooLong && actual == expected;

        if (!tooLong)
            deleteList(work);

        if (!valid)
            return -1.0;

        times.push_back(timeUs);
    }

    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

static double runForwardListSort(
    ForwardListSortFunction sort,
    const std::vector<int> &input,
    const std::vector<int> &expected,
    int repeats)
{
    std::vector<double> times;

    for (int i = 0; i < std::max(repeats, 1); ++i)
    {
        std::forward_list<int> work(input.begin(), input.end());

        const auto start = std::chrono::steady_clock::now();
        sort(work);
        const auto stop = std::chrono::steady_clock::now();

        const double timeUs =
            std::chrono::duration<double, std::micro>(
                stop - start)
                .count();

        const std::vector<int> actual(work.begin(), work.end());

        if (actual != expected)
            return -1.0;

        times.push_back(timeUs);
    }

    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

static std::string makeResultLine(
    const std::string &dataset,
    std::size_t size,
    const std::string &algorithm,
    double customTime,
    double forwardListTime,
    bool forwardListImplemented)
{
    std::ostringstream line;

    line << dataset << '\t'
         << size << '\t'
         << algorithm << '\t'
         << std::fixed << std::setprecision(3);

    if (customTime < 0.0)
        line << "INVALID";
    else
        line << customTime;

    line << '\t';

    if (!forwardListImplemented)
    {
        line << "NOT_IMPLEMENTED\tN/A\tNOT_IMPLEMENTED";
        return line.str();
    }

    if (forwardListTime < 0.0)
    {
        line << "INVALID\tN/A\tINVALID";
        return line.str();
    }

    line << forwardListTime << '\t';

    if (customTime <= 0.0)
    {
        line << "N/A\tCUSTOM_INVALID_OR_ZERO";
        return line.str();
    }

    const double ratio = forwardListTime / customTime;

    line << ratio << '\t';

    if (ratio > 1.0)
    {
        line << "forward_list slower x" << ratio;
    }
    else if (ratio == 0.0)
    {
        line << "forward_list time below timer resolution";
    }
    else if (ratio < 1.0)
    {
        line << "forward_list faster x" << (1.0 / ratio);
    }
    else
    {
        line << "equal";
    }

    return line.str();
}

BenchmarkSummary runAllBenchmarks(
    const std::string &dataRoot,
    int repeats,
    const std::function<void(const std::string &)> &onResult)
{
    BenchmarkSummary summary;

    const std::vector<std::string> files = listAllDataFiles(dataRoot);

    if (files.empty())
    {
        std::cerr << "[skip] no data files in "
                  << dataRoot << '\n';
        return summary;
    }

    for (const std::string &file : files)
    {
        const std::vector<int> values = loadValues(file);
        Node *input = createList(values.data(), values.size());

        std::vector<int> expected = values;
        std::sort(expected.begin(), expected.end());

        for (const Algorithm &algorithm : algorithms())
        {
            const double customTime = runNodeSort(
                algorithm.sort,
                input,
                expected,
                repeats);

            const bool implemented =
                algorithm.forwardListSort != nullptr;

            const double forwardListTime = implemented
                                               ? runForwardListSort(
                                                     algorithm.forwardListSort,
                                                     values,
                                                     expected,
                                                     repeats)
                                               : -1.0;

            ++summary.total;

            if (customTime < 0.0 ||
                (implemented && forwardListTime < 0.0))
            {
                ++summary.invalid;
            }

            if (!implemented)
                ++summary.notImplemented;

            if (onResult)
            {
                onResult(makeResultLine(
                    datasetName(file),
                    values.size(),
                    algorithm.name,
                    customTime,
                    forwardListTime,
                    implemented));
            }
        }

        deleteList(input);
    }

    return summary;
}