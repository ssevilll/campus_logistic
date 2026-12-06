#include "Roster.h"

using namespace std;

Vehicle *Roster::find(const string &id)
{
    for (auto n = head.get(); n; n = n->next.get())
        if (n->v.id == id)
            return &n->v;
    return nullptr;
}

bool Roster::add(Vehicle v)
{
    if (find(v.id))
        return false;
    auto n = make_unique<Node>(v);
    n->next = move(head);
    head = move(n);
    return true;
}

bool Roster::erase(const string &id)
{
    auto p = &head;
    while (*p)
    {
        if ((*p)->v.id == id)
        {
            auto tmp = move((*p)->next);
            *p = move(tmp);
            return true;
        }
        p = &(*p)->next;
    }
    return false;
}
