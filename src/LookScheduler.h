#pragma once
#include "Scheduler.h"

class LookScheduler : public Scheduler {
public:
    int assign(const Request& request, const std::vector<Elevator>& elevators) override;
};