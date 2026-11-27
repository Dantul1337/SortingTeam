#include "benchmark.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>

#ifndef SORT_PROJECT_ROOT
#define SORT_PROJECT_ROOT "."
#endif

namespace
{

    struct Options
    {
        std::string dataDir = std::string(SORT_PROJECT_ROOT) + "/data";
        std::string outFile = std::string(SORT_PROJECT_ROOT) + "/results/results.tsv";
        int repeats = 5;
    };

    void printUsage()
    {
        std::cout << "Использование: sort_benchmark [параметры]\n"
                     "  --data DIR      папка с данными (по умолчанию <проект>/data)\n"
                     "  --out FILE      файл результатов (по умолчанию <проект>/results/results.tsv)\n"
                     "  --repeats N     сколько раз повторять каждый замер, берётся медиана (по умолчанию 5)\n"
                     "  --help          эта справка\n";
    }

    bool parseArgs(int argc, char **argv, Options &options, int &exitCode)
    {
        for (int i = 1; i < argc; ++i)
        {
            const std::string arg = argv[i];
            if (arg == "--help" || arg == "-h")
            {
                printUsage();
                exitCode = 0;
                return false;
            }

            const bool known = arg == "--data" || arg == "--out" || arg == "--repeats";
            if (!known || i + 1 >= argc)
            {
                std::cerr << "Неизвестный параметр или не указано значение: " << arg << "\n\n";
                printUsage();
                exitCode = 2;
                return false;
            }

            const std::string value = argv[++i];
            if (arg == "--data")
                options.dataDir = value;
            else if (arg == "--out")
                options.outFile = value;
            else
            {
                try
                {
                    options.repeats = std::stoi(value);
                }
                catch (const std::exception &)
                {
                    options.repeats = 0;
                }
                if (options.repeats < 1)
                {
                    std::cerr << "--repeats должен быть целым числом >= 1\n";
                    exitCode = 2;
                    return false;
                }
            }
        }
        return true;
    }

}

void printTableHeader()
{
    std::cout
        << std::left
        << std::setw(22) << "dataset" << " | "
        << std::right
        << std::setw(8) << "size" << " | "
        << std::left
        << std::setw(16) << "algorithm" << " | "
        << std::right
        << std::setw(14) << "custom_us" << " | "
        << std::setw(19) << "forward_list_us" << " | "
        << std::setw(20) << "forward_list/custom" << " | "
        << "comparison\n";
}

void printTableRow(const std::string &line)
{
    std::istringstream row(line);

    std::string dataset;
    std::string size;
    std::string algorithm;
    std::string customTime;
    std::string forwardTime;
    std::string ratio;
    std::string comparison;

    std::getline(row, dataset, '\t');
    std::getline(row, size, '\t');
    std::getline(row, algorithm, '\t');
    std::getline(row, customTime, '\t');
    std::getline(row, forwardTime, '\t');
    std::getline(row, ratio, '\t');
    std::getline(row, comparison);

    std::cout
        << std::left
        << std::setw(22) << dataset << " | "
        << std::right
        << std::setw(8) << size << " | "
        << std::left
        << std::setw(16) << algorithm << " | "
        << std::right
        << std::setw(14) << customTime << " | "
        << std::setw(19) << forwardTime << " | "
        << std::setw(20) << ratio << " | "
        << comparison << '\n';
}

int main(int argc, char **argv)
{
    Options options;
    int exitCode = 0;
    if (!parseArgs(argc, argv, options, exitCode))
    {
        return exitCode;
    }

#ifndef NDEBUG
    std::cerr << "ВНИМАНИЕ: это Debug-сборка, времена не годятся для итогового замера. "
                 "Собери в Release.\n";
#endif

    try
    {
        const std::filesystem::path outPath(options.outFile);
        if (outPath.has_parent_path())
        {
            std::filesystem::create_directories(outPath.parent_path());
        }

        std::ofstream out(outPath);
        if (!out)
        {
            std::cerr << "Не удалось открыть файл результатов: " << options.outFile << '\n';
            return 1;
        }

        const std::string header =
            "dataset\tsize\talgorithm\tcustom_us\t"
            "forward_list_us\tforward_list/custom\tcomparison";

        out << header << '\n';

        std::cout << "Данные: " << options.dataDir
                  << ", повторов: " << options.repeats
                  << ", результаты: " << options.outFile << "\n\n";

        printTableHeader();

        const BenchmarkSummary summary = runAllBenchmarks(
            options.dataDir,
            options.repeats,
            [&out](const std::string &line)
            {
                printTableRow(line);
                out << line << '\n';
            });

        std::cout << "\nСравнений: " << summary.total
                  << ", некорректных результатов: " << summary.invalid
                  << ", forward_list ещё не реализован: "
                  << summary.notImplemented << '\n';

        if (summary.invalid > 0)
        {
            std::cout << "-1 значит, что после сортировки список "
                         "не отсортирован или потерял элементы "
                         "(или алгоритм ещё заглушка).\n";
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}