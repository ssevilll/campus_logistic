#pragma once
#include "Common.h"
#include <vector>

struct Route
{
    ll cost = INF;
    std::vector<std::string> path;
};
class Graph
{
    struct Edge
    {
        int to;
        ll weight;
        bool open = true;
    };
    std::vector<std::string> names;
    std::vector<std::vector<Edge>> adj;

public:
    int index(const std::string &s) const;
    void vertex(std::string s);
    void road(std::string a, std::string b, ll w);
    void closure(std::string a, std::string b, bool open);
    Route route(std::string a, std::string b) const;
};
std::string pathText(const Route &r);
