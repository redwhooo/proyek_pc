#include "dataset_generator.h"
#include <vector>
#include <algorithm>
#include <random>

std::vector<Task> generateDataset(int totalTasks)
{
    std::vector<Task> tasks;

    int lightCount = totalTasks * 0.30;
    int mediumCount = totalTasks * 0.40;
    int heavyCount = totalTasks - lightCount - mediumCount;

    for (int i = 0; i < lightCount; i++)
    {
        tasks.push_back({TaskType::LIGHT});
    }

    for (int i = 0; i < mediumCount; i++)
    {
        tasks.push_back({TaskType::MEDIUM});
    }

    for (int i = 0; i < heavyCount; i++)
    {
        tasks.push_back({TaskType::HEAVY});
    }

    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(tasks.begin(), tasks.end(), gen);

    return tasks;
}