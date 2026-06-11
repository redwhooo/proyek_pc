#pragma once

#include <vector>

#include "task.h"

long long runParallel(
    const std::vector<Task>& tasks,
    int numThreads
);