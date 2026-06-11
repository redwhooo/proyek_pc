#include "workload.h"

#include <cstdint>

void executeTask(const Task& task)
{
    volatile uint64_t result = 0;

    switch (task.type)
    {
        case TaskType::LIGHT:

            for (int i = 0; i < 10000; i++)
            {
                result += (i * i) % 97;
            }

            break;

        case TaskType::MEDIUM:

            for (int i = 0; i < 100000; i++)
            {
                result += (i * i) % 97;
            }

            break;

        case TaskType::HEAVY:

            for (int i = 0; i < 1000000; i++)
            {
                result += (i * i) % 97;
            }

            break;
    }
}