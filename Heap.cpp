#include "Heap.h"

using namespace std;

#include <utility>
bool Heap::higher(Request *x, Request *y) { return x->urgency != y->urgency ? x->urgency > y->urgency : x->arrival < y->arrival; }

void Heap::up(size_t i)
{
    while (i)
    {
        size_t p = (i - 1) / 2;
        if (!higher(a[i], a[p]))
            break;
        swap(a[i], a[p]);
        i = p;
    }
}

void Heap::down(size_t i)
{
    for (;;)
    {
        size_t b = i, l = i * 2 + 1, r = l + 1;
        if (l < a.size() && higher(a[l], a[b]))
            b = l;
        if (r < a.size() && higher(a[r], a[b]))
            b = r;
        if (b == i)
            return;
        swap(a[i], a[b]);
        i = b;
    }
}

void Heap::at(size_t i)
{
    a[i] = a.back();
    a.pop_back();
    if (i < a.size())
    {
        if (i && higher(a[i], a[(i - 1) / 2]))
            up(i);
        else
            down(i);
    }
}

void Heap::push(Request *r)
{
    a.push_back(r);
    up(a.size() - 1);
}

Request *Heap::top() const { return a.empty() ? nullptr : a[0]; }

Request *Heap::pop()
{
    auto r = top();
    if (r)
        at(0);
    return r;
}

bool Heap::remove(Request *r)
{
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i] == r)
        {
            at(i);
            return true;
        }
    return false;
}

Heap Heap::copy() const { return *this; }
