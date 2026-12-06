#include "Engine.h"

using namespace std;

#include <iostream>
#include <sstream>
#include <stdexcept>
Request *Engine::request(string id)
{
    for (auto &r : requests)
        if (r->id == id)
            return r.get();
    return nullptr;
}

void Engine::ready() { require(started, "initialize map with START first"); }

void Engine::building(string s) { require(graph.index(s) >= 0, "unknown vertex"); }

ll Engine::number(const string &s)
{
    size_t n = 0;
    ll x;
    try
    {
        x = stoll(s, &n);
    }
    catch (...)
    {
        throw runtime_error("invalid integer");
    }
    require(n == s.size(), "invalid integer");
    return x;
}

void Engine::count(const vector<string> &a, size_t n) { require(a.size() == n, "wrong number of arguments"); }

void Engine::addRequest(string id, string dest, string pkg, bool em, int urg)
{
    require(!request(id), "duplicate request ID");
    auto r = make_unique<Request>();
    r->id = id;
    r->dest = dest;
    r->pkg = pkg;
    r->emergency = em;
    r->urgency = urg;
    r->arrival = event;
    auto ptr = r.get();
    requests.push_back(move(r));
    if (em)
        emergencies.push(ptr);
    else
        routine.push(ptr);
}

pair<Vehicle *, Route> Engine::best(Request *r)
{
    Vehicle *chosen = nullptr;
    Route route;
    vehicles.each([&](Vehicle &v)
                  {if(!v.task.empty()||!(r->emergency?v.emergency:v.routine))return;auto candidate=graph.route(v.loc,r->dest);if(candidate.cost!=INF&&(!chosen||candidate.cost<route.cost||(candidate.cost==route.cost&&v.id<chosen->id))){chosen=&v;route=move(candidate);} });
    return {chosen, route};
}

string Engine::dispatch()
{
    Request *selected = nullptr;
    Vehicle *v = nullptr;
    Route path;
    auto scan = emergencies.copy();
    while (auto r = scan.pop())
    {
        auto b = best(r);
        if (b.first)
        {
            selected = r;
            v = b.first;
            path = move(b.second);
            break;
        }
    }
    if (!selected)
        for (auto r : routine.items())
        {
            auto b = best(r);
            if (b.first)
            {
                selected = r;
                v = b.first;
                path = move(b.second);
                break;
            }
        }
    if (!selected)
        return "NO ASSIGNMENT";
    if (selected->emergency)
        emergencies.remove(selected);
    else
        routine.remove(selected);
    selected->state = State::Assigned;
    selected->vehicle = v->id;
    v->task = selected->id;
    return "ASSIGNED " + selected->id + " " + v->id + " " + pathText(path);
}

string Engine::execute(const vector<string> &a, ostream &o)
{
    const string &c = a[0];
    if (c == "VERTEX")
    {
        count(a, 2);
        require(!started, "map frozen");
        graph.vertex(a[1]);
        return "OK";
    }
    if (c == "ROAD")
    {
        count(a, 4);
        require(!started, "map frozen");
        graph.road(a[1], a[2], number(a[3]));
        return "OK";
    }
    if (c == "START")
    {
        count(a, 1);
        require(!started, "already started");
        started = true;
        return "OK";
    }
    if (c == "AUDIT")
    {
        count(a, 1);
        audit.show(o);
        return "OK";
    }
    if (c == "VEHICLE")
    {
        count(a, 4);
        building(a[2]);
        require(a[3] == "R" || a[3] == "E" || a[3] == "B", "capability must be R, E or B");
        require(vehicles.add({a[1], a[2], a[3] != "E", a[3] != "R", ""}), "duplicate vehicle ID");
        return "OK";
    }
    ready();
    if (c == "DELETE_VEHICLE")
    {
        count(a, 2);
        auto v = vehicles.find(a[1]);
        require(v, "unknown vehicle");
        require(v->task.empty(), "vehicle busy");
        vehicles.erase(a[1]);
        return "OK";
    }
    if (c == "PACKAGE")
    {
        count(a, 3);
        building(a[2]);
        require(packages.insert({a[1], a[2]}), "duplicate package ID");
        return "OK";
    }
    if (c == "FIND_PACKAGE")
    {
        count(a, 2);
        auto p = packages.find(a[1]);
        require(p, "unknown package");
        return p->id + " " + p->dest;
    }
    if (c == "PACKAGES")
    {
        count(a, 1);
        o << "PACKAGES";
        packages.show(o);
        o << '\n';
        return "OK";
    }
    if (c == "DELETE_PACKAGE")
    {
        count(a, 2);
        require(packages.find(a[1]), "unknown package");
        for (auto &r : requests)
            require(r->pkg != a[1] || (r->state != State::Pending && r->state != State::Assigned), "package in use");
        packages.erase(a[1]);
        return "OK";
    }
    if (c == "ROUTINE")
    {
        count(a, 3);
        auto p = packages.find(a[2]);
        require(p, "unknown package");
        addRequest(a[1], p->dest, p->id, false, 0);
        return "OK";
    }
    if (c == "EMERGENCY")
    {
        count(a, 4);
        building(a[2]);
        ll u = number(a[3]);
        require(u >= 1 && u <= 5, "urgency must be 1..5");
        addRequest(a[1], a[2], "", true, int(u));
        return "OK";
    }
    if (c == "DISPATCH")
    {
        count(a, 1);
        return dispatch();
    }
    if (c == "COMPLETE" || c == "CANCEL")
    {
        count(a, 2);
        auto r = request(a[1]);
        require(r, "unknown request");
        if (c == "CANCEL")
        {
            require(r->state == State::Pending, "request is not pending");
            if (r->emergency)
                emergencies.remove(r);
            else
                routine.remove(r);
            r->state = State::Cancelled;
            return "CANCELLED " + r->id;
        }
        require(r->state == State::Assigned, "request is not assigned");
        auto v = vehicles.find(r->vehicle);
        require(v && v->task == r->id, "inconsistent assignment");
        v->loc = r->dest;
        v->task.clear();
        r->state = State::Completed;
        return "COMPLETED " + r->id + " " + v->id + " at=" + v->loc;
    }
    if (c == "REQUEST" || c == "REQUESTS")
    {
        count(a, c == "REQUEST" ? 2 : 1);
        if (c == "REQUEST")
            require(request(a[1]), "unknown request");
        for (auto &r : requests)
            if (c == "REQUESTS" || r->id == a[1])
                o << r->id << ' ' << (r->emergency ? "emergency" : "routine") << " dest=" << r->dest << " arrival=" << r->arrival << " urgency=" << r->urgency << " package=" << (r->pkg.empty() ? "-" : r->pkg) << " state=" << stateName(r->state) << " vehicle=" << (r->vehicle.empty() ? "-" : r->vehicle) << '\n';
        return "OK";
    }
    if (c == "VEHICLES" || c == "FIND_VEHICLE")
    {
        count(a, c == "VEHICLES" ? 1 : 2);
        if (c == "FIND_VEHICLE")
            require(vehicles.find(a[1]), "unknown vehicle");
        vehicles.each([&](Vehicle &v)
                      {if(c=="VEHICLES"||v.id==a[1])o<<v.id<<" loc="<<v.loc<<" capability="<<(v.routine?(v.emergency?"B":"R"):"E")<<" state="<<(v.task.empty()?"available":"busy")<<" task="<<(v.task.empty()?"-":v.task)<<'\n'; });
        return "OK";
    }
    if (c == "FRONT" || c == "TOP")
    {
        count(a, 1);
        auto r = c == "FRONT" ? routine.front() : emergencies.top();
        return r ? r->id : "EMPTY";
    }
    if (c == "ROUTE")
    {
        count(a, 3);
        return pathText(graph.route(a[1], a[2]));
    }
    if (c == "CLOSE" || c == "REOPEN")
    {
        count(a, 3);
        graph.closure(a[1], a[2], c == "REOPEN");
        return "OK";
    }
    if (c == "WINDOWS")
    {
        require(a.size() >= 2 && (a.size() - 2) % 3 == 0, "use WINDOWS vehicle [id start end]...");
        require(vehicles.find(a[1]), "unknown vehicle");
        struct Window
        {
            string id;
            ll s, e;
        };
        vector<Window> w;
        for (size_t i = 2; i < a.size(); i += 3)
        {
            ll s = number(a[i + 1]), e = number(a[i + 2]);
            require(s >= 0 && e > s, "invalid interval");
            for (auto x : w)
                require(x.id != a[i], "duplicate interval ID");
            w.push_back({a[i], s, e});
        }
        auto earlier = [](const Window &x, const Window &y)
        {if(x.e!=y.e)return x.e<y.e;if(x.s!=y.s)return x.s<y.s;return x.id<y.id; };
        for (size_t i = 1; i < w.size(); ++i)
        {
            auto x = w[i];
            size_t j = i;
            while (j && earlier(x, w[j - 1]))
            {
                w[j] = w[j - 1];
                --j;
            }
            w[j] = x;
        }
        ll end = 0;
        int n = 0;
        string ids;
        for (auto x : w)
            if (x.s >= end)
            {
                end = x.e;
                ++n;
                ids += " " + x.id;
            }
        return "WINDOWS count=" + to_string(n) + ids;
    }
    throw runtime_error("unknown command");
}

void Engine::line(string input, ostream &o)
{
    istringstream in(input);
    vector<string> a;
    string t;
    while (in >> t)
        a.push_back(t);
    if (a.empty() || a[0][0] == '#')
        return;
    ++event;
    try
    {
        if (a[0] == "AUDIT" && a.size() == 1)
        {
            audit.append(event, input + " => OK");
            execute(a, o);
            o << event << " OK\n";
            return;
        }
        string result = execute(a, o);
        audit.append(event, input + " => " + result);
        o << event << ' ' << result << '\n';
    }
    catch (const exception &e)
    {
        string result = string("ERROR ") + e.what();
        audit.append(event, input + " => " + result);
        o << event << ' ' << result << '\n';
    }
}
