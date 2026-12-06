#include "Graph.h"

using namespace std;

#include <algorithm>
int Graph::index(const string &s) const
{
    for (size_t i = 0; i < names.size(); ++i)
        if (names[i] == s)
            return int(i);
    return -1;
}

void Graph::vertex(string s)
{
    require(index(s) < 0, "duplicate vertex");
    names.push_back(s);
    adj.emplace_back();
}

void Graph::road(string a, string b, ll w)
{
    int u = index(a), v = index(b);
    require(u >= 0 && v >= 0 && u != v, "invalid road endpoints");
    require(w >= 0 && w <= 2147483647LL, "invalid road weight");
    for (auto &e : adj[u])
        require(e.to != v, "duplicate road");
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
}

void Graph::closure(string a, string b, bool open)
{
    int u = index(a), v = index(b);
    require(u >= 0 && v >= 0, "unknown vertex");
    Edge *x = nullptr, *y = nullptr;
    for (auto &e : adj[u])
        if (e.to == v)
            x = &e;
    for (auto &e : adj[v])
        if (e.to == u)
            y = &e;
    require(x && y, "unknown road");
    require(x->open != open, "road already in requested state");
    x->open = y->open = open;
}

Route Graph::route(string a, string b) const
{
    int s = index(a), t = index(b);
    require(s >= 0 && t >= 0, "unknown vertex");
    int n = int(names.size());
    vector<ll> d(n, INF);
    vector<int> prev(n, -1);
    vector<bool> done(n, false);
    d[s] = 0;
    for (int k = 0; k < n; ++k)
    {
        int u = -1;
        for (int i = 0; i < n; ++i)
            if (!done[i] && d[i] != INF && (u < 0 || d[i] < d[u] || (d[i] == d[u] && names[i] < names[u])))
                u = i;
        if (u < 0)
            break;
        done[u] = true;
        if (u == t)
            break;
        for (auto e : adj[u])
            if (e.open && !done[e.to] && d[u] <= INF - e.weight && d[u] + e.weight < d[e.to])
            {
                d[e.to] = d[u] + e.weight;
                prev[e.to] = u;
            }
    }
    if (d[t] == INF)
        return {};
    Route r;
    r.cost = d[t];
    for (int i = t; i != -1; i = prev[i])
        r.path.push_back(names[i]);
    reverse(r.path.begin(), r.path.end());
    return r;
}

string pathText(const Route &r)
{
    if (r.cost == INF)
        return "UNREACHABLE";
    string s;
    for (auto &v : r.path)
    {
        if (!s.empty())
            s += "-";
        s += v;
    }
    return "cost=" + to_string(r.cost) + " path=" + s;
}
