#pragma once
#include "Enums.h"

enum class RequestType {
    HALL,
    DESTINATION
};

struct Request {
    int floor;
    RequestType type;
    Direction direction;
    int timeCreated;

    Request(int floor, RequestType type, Direction direction, int timeCreated)
        : floor(floor), type(type), direction(direction), timeCreated(timeCreated) {}
};