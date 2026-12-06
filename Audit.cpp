#include "Audit.h"

using namespace std;

#include <ostream>
void Audit::append(ll e, string d)
{
    auto n = make_unique<Node>(e, move(d));
    n->prev = tail;
    auto p = n.get();
    if (tail)
        tail->next = move(n);
    else
        head = move(n);
    tail = p;
}

void Audit::show(ostream &o) const
{
    for (auto n = head.get(); n; n = n->next.get())
        o << n->event << ' ' << n->desc << '\n';
}
