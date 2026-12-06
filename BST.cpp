#include "BST.h"

using namespace std;

#include <ostream>
bool BST::insert(unique_ptr<Node> &n, Package p)
{
    if (!n)
    {
        n = make_unique<Node>(p);
        return true;
    }
    if (p.id == n->p.id)
        return false;
    return insert(p.id < n->p.id ? n->left : n->right, p);
}

bool BST::erase(unique_ptr<Node> &n, const string &id)
{
    if (!n)
        return false;
    if (id < n->p.id)
        return erase(n->left, id);
    if (id > n->p.id)
        return erase(n->right, id);
    if (!n->left)
    {
        auto tmp = move(n->right);
        n = move(tmp);
    }
    else if (!n->right)
    {
        auto tmp = move(n->left);
        n = move(tmp);
    }
    else
    {
        Node *s = n->right.get();
        while (s->left)
            s = s->left.get();
        n->p = s->p;
        string k = s->p.id;
        erase(n->right, k);
    }
    return true;
}

void BST::show(const Node *n, ostream &o)
{
    if (!n)
        return;
    show(n->left.get(), o);
    o << ' ' << n->p.id << ':' << n->p.dest;
    show(n->right.get(), o);
}

bool BST::insert(Package p) { return insert(root, p); }

bool BST::erase(string id) { return erase(root, id); }

const Package *BST::find(string id) const
{
    auto n = root.get();
    while (n)
    {
        if (id == n->p.id)
            return &n->p;
        n = id < n->p.id ? n->left.get() : n->right.get();
    }
    return nullptr;
}

void BST::show(ostream &o) const { show(root.get(), o); }
