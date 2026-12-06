#pragma once
#include "BST.h"
#include "Roster.h"
#include "FIFO.h"
#include "Heap.h"
#include "Graph.h"
#include "Audit.h"
#include <utility>

class Engine
{
    BST packages;
    Roster vehicles;
    FIFO routine;
    Heap emergencies;
    Graph graph;
    Audit audit;
    std::vector<std::unique_ptr<Request>> requests;
    bool started = false;
    ll event = 0;
    Request *request(std::string id);
    void ready();
    void building(std::string s);
    static ll number(const std::string &s);
    static void count(const std::vector<std::string> &a, std::size_t n);
    void addRequest(std::string id, std::string dest, std::string pkg, bool em, int urg);
    std::pair<Vehicle *, Route> best(Request *r);
    std::string dispatch();
    std::string execute(const std::vector<std::string> &a, std::ostream &o);

public:
    void line(std::string input, std::ostream &o);
};
