#pragma once
#include "Models.h"
#include <vector>

class FIFO
{
    std::vector<Request *> a;

public:
    void push(Request *r);
    Request *front() const;
    Request *pop();
    bool remove(Request *r);
    const std::vector<Request *> &items() const;
};
