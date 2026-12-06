#pragma once
#include "Common.h"
#include <memory>
#include <iosfwd>
#include <utility>

class Audit
{
    struct Node
    {
        ll event;
        std::string desc;
        Node *prev = nullptr;
        std::unique_ptr<Node> next;
        Node(ll e, std::string d) : event(e), desc(std::move(d)) {}
    };
    std::unique_ptr<Node> head;
    Node *tail = nullptr;

public:
    void append(ll e, std::string d);
    void show(std::ostream &o) const;
};
