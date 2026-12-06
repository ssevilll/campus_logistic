#pragma once
#include "Models.h"
#include <memory>
#include <iosfwd>

class BST
{
    struct Node
    {
        Package p;
        std::unique_ptr<Node> left, right;
        explicit Node(Package x) : p(x) {}
    };
    std::unique_ptr<Node> root;
    static bool insert(std::unique_ptr<Node> &n, Package p);
    static bool erase(std::unique_ptr<Node> &n, const std::string &id);
    static void show(const Node *n, std::ostream &o);

public:
    bool insert(Package p);
    bool erase(std::string id);
    const Package *find(std::string id) const;
    void show(std::ostream &o) const;
};
