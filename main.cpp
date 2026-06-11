#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>

#include "dataset_generator.h"
#include "workload.h"
#include "experiment.h"

int main()
{
    auto tasks = generateDataset(10000);

    // serial
    auto start =
        std::chrono::high_resolution_clock::now();

    for (const auto& task : tasks)
    {
        executeTask(task);
    }

    auto end =
        std::chrono::high_resolution_clock::now();

    long long serialTime =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            end - start
        ).count();

    std::cout << "\n===== SERIAL =====\n";
    std::cout << "Time : " << serialTime << " ms\n";

    // CSV
    std::ofstream file("results.csv");
    file << "threads,run,time\n";

    // parallel
    std::vector<int> threadCounts =
    {
        1,
        2,
        4,
        8,
        16
    };

    std::cout << "\n===== PARALLEL =====\n";

    for (int threads : threadCounts)
    {
        std::cout
            << "\n========== "
            << threads
            << " THREAD ==========\n";

        for (int run = 1; run <= 5; run++)
        {
            long long parallelTime =
                runParallel(tasks, threads);

            double speedup =
                static_cast<double>(serialTime)
                / parallelTime;

            double efficiency =
                speedup / threads;

            // output
            std::cout
                << "Run "
                << run
                << '\n';

            std::cout
                << "Time       : "
                << parallelTime
                << " ms\n";

            std::cout
                << "Speedup    : "
                << speedup
                << '\n';

            std::cout
                << "Efficiency : "
                << efficiency * 100
                << "%\n\n";

            file
                << threads
                << ","
                << run
                << ","
                << parallelTime
                << "\n";
        }
    }

    file.close();

    return 0;
}