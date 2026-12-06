#pragma once
#include "Common.h"

struct Package
{
    std::string id, dest;
};
struct Vehicle
{
    std::string id, loc;
    bool routine, emergency;
    std::string task;
};
enum class State
{
    Pending,
    Assigned,
    Completed,
    Cancelled
};
std::string stateName(State s);
struct Request
{
    std::string id, dest, pkg;
    bool emergency;
    int urgency;
    ll arrival;
    State state = State::Pending;
    std::string vehicle;
};
