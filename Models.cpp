#include "Models.h"

using namespace std;

string stateName(State s)
{
    switch (s)
    {
    case State::Pending:
        return "pending";
    case State::Assigned:
        return "assigned";
    case State::Completed:
        return "completed";
    case State::Cancelled:
        return "cancelled";
    }
    return "?";
}
