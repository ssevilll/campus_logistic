#pragma once
#include "Models.h"
#include <vector>
#include <cstddef>

class Heap
{
    std::vector<Request *> a;
    static bool higher(Request *x, Request *y);
    void up(std::size_t i);
    void down(std::size_t i);
    void at(std::size_t i);

public:
    void push(Request *r);
    Request *top() const;
    Request *pop();
    bool remove(Request *r);
    Heap copy() const;
};
