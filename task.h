#pragma once

enum class TaskType
{
    LIGHT,
    MEDIUM,
    HEAVY
};

struct Task
{
    TaskType type;
};