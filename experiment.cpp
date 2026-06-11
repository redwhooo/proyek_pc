#include "experiment.h"

#include <chrono>

#include "thread_pool.h"
#include "workload.h"

long long runParallel(
    const std::vector<Task>& tasks,
    int numThreads
)
{
    ThreadPool pool(numThreads);

    auto start =
        std::chrono::high_resolution_clock::now();

    for (const auto& task : tasks)
    {
        pool.enqueue(
            [task]()
            {
                executeTask(task);
            }
        );
    }

    pool.waitForCompletion();

    auto end =
        std::chrono::high_resolution_clock::now();

    return std::chrono::duration_cast<
        std::chrono::milliseconds
    >(end - start).count();
}