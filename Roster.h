#pragma once
#include "Models.h"
#include <memory>

class Roster
{
    struct Node
    {
        Vehicle v;
        std::unique_ptr<Node> next;
        explicit Node(Vehicle x) : v(x) {}
    };
    std::unique_ptr<Node> head;

public:
    Vehicle *find(const std::string &id);
    bool add(Vehicle v);
    bool erase(const std::string &id);
    template <class F>
    void each(F f)
    {
        for (auto n = head.get(); n; n = n->next.get())
            f(n->v);
    }
};
