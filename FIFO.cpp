#include "FIFO.h"

using namespace std;

void FIFO::push(Request *r) { a.push_back(r); }

Request *FIFO::front() const { return a.empty() ? nullptr : a.front(); }

Request *FIFO::pop()
{
    auto r = front();
    if (r)
        a.erase(a.begin());
    return r;
}

bool FIFO::remove(Request *r)
{
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i] == r)
        {
            a.erase(a.begin() + i);
            return true;
        }
    return false;
}

const vector<Request *> &FIFO::items() const { return a; }
