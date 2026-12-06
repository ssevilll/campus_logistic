#include "Engine.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
using namespace std;
#include <cassert>
string run(Engine &e, const string &input)
{
    ostringstream out;
    e.line(input, out);
    return out.str();
}
void has(const string &result, const string &expected)
{
    if (result.find(expected) == string::npos)
    {
        cerr << "Expected: " << expected << "\nActual: " << result;
        abort();
    }
}
void init(Engine &e)
{
    for (auto s : {"VERTEX A", "VERTEX B", "VERTEX C", "VERTEX D", "VERTEX X", "ROAD A B 2", "ROAD B C 3", "ROAD A C 8", "ROAD C D 2", "ROAD B D 7", "START"})
        has(run(e, s), "OK");
}
int main()
{
    {
        BST t;
        assert(!t.erase("x"));
        assert(!t.find("x"));
        for (auto s : {"M", "C", "T", "A", "D", "Z"})
            assert(t.insert({s, "A"}));
        assert(!t.insert({"M", "B"}));
        assert(t.erase("A"));
        assert(t.erase("C"));
        assert(t.erase("M"));
        assert(!t.find("M") && t.find("D") && t.find("Z"));
        assert(t.erase("D"));
        assert(t.erase("T"));
        assert(t.erase("Z"));
        assert(!t.find("Z"));
    }
    {
        Roster r;
        assert(!r.find("V"));
        assert(!r.erase("V"));
        assert(r.add({"V", "A", true, false, ""}));
        assert(!r.add({"V", "B", true, true, ""}));
        r.find("V")->task = "R";
        assert(r.find("V")->task == "R");
        assert(r.erase("V"));
        assert(!r.find("V"));
    }
    {
        Request a{}, b{}, c{};
        a.urgency = b.urgency = 5;
        c.urgency = 1;
        a.arrival = 1;
        b.arrival = 2;
        c.arrival = 3;
        FIFO q;
        assert(!q.front() && !q.pop());
        q.push(&a);
        q.push(&b);
        q.push(&c);
        assert(q.remove(&b));
        assert(q.front() == &a && q.pop() == &a && q.pop() == &c && !q.pop());
        Heap h;
        assert(!h.top() && !h.pop());
        h.push(&b);
        h.push(&c);
        h.push(&a);
        assert(h.top() == &a);
        assert(h.remove(&b));
        assert(h.pop() == &a && h.pop() == &c && !h.pop());
        h.push(&b);
        h.push(&a);
        assert(h.pop() == &a && h.pop() == &b);
    }
    {
        Graph g;
        g.vertex("A");
        g.vertex("B");
        g.vertex("C");
        g.road("A", "B", 0);
        g.road("B", "C", 2);
        g.road("A", "C", 8);
        assert(g.route("A", "A").cost == 0);
        assert(g.route("A", "C").cost == 2);
        g.closure("B", "C", false);
        assert(g.route("A", "C").cost == 8);
        g.closure("A", "C", false);
        assert(g.route("A", "C").cost == INF);
        g.closure("B", "C", true);
        assert(g.route("A", "C").cost == 2);
    }
    {
        Engine e;
        init(e);
        has(run(e, "VEHICLE V1 A B"), "OK");
        has(run(e, "PACKAGE P1 C"), "OK");
        has(run(e, "ROUTINE R1 P1"), "OK");
        has(run(e, "EMERGENCY E1 D 5"), "OK");
        has(run(e, "DISPATCH"), "ASSIGNED E1 V1 cost=7 path=A-B-C-D");
        has(run(e, "CANCEL E1"), "ERROR");
        has(run(e, "DELETE_VEHICLE V1"), "ERROR");
        has(run(e, "COMPLETE E1"), "COMPLETED E1 V1 at=D");
        has(run(e, "REQUEST R1"), "state=pending");
        has(run(e, "FIND_VEHICLE V1"), "loc=D capability=B state=available");
        has(run(e, "DISPATCH"), "ASSIGNED R1 V1 cost=2 path=D-C");
        has(run(e, "DELETE_PACKAGE P1"), "ERROR package in use");
        has(run(e, "COMPLETE R1"), "COMPLETED R1");
        has(run(e, "DELETE_PACKAGE P1"), "OK");
        has(run(e, "COMPLETE R1"), "ERROR");
        has(run(e, "AUDIT"), "CANCEL E1 => ERROR");
    }
    {
        Engine e;
        init(e);
        has(run(e, "FRONT"), "EMPTY");
        has(run(e, "TOP"), "EMPTY");
        has(run(e, "DISPATCH"), "NO ASSIGNMENT");
        has(run(e, "ROAD A B 2"), "ERROR map frozen");
        has(run(e, "VEHICLE V2 A B"), "OK");
        has(run(e, "VEHICLE V1 A B"), "OK");
        has(run(e, "VEHICLE V1 A B"), "ERROR duplicate");
        has(run(e, "EMERGENCY E0 X 5"), "OK");
        has(run(e, "EMERGENCY E1 B 4"), "OK");
        has(run(e, "EMERGENCY E2 B 4"), "OK");
        has(run(e, "EMERGENCY E2 B 5"), "ERROR duplicate");
        has(run(e, "DISPATCH"), "ASSIGNED E1 V1");
        has(run(e, "TOP"), "E0");
        has(run(e, "DISPATCH"), "ASSIGNED E2 V2");
        has(run(e, "DISPATCH"), "NO ASSIGNMENT");
        has(run(e, "CANCEL E0"), "CANCELLED E0");
        has(run(e, "TOP"), "EMPTY");
        has(run(e, "EMERGENCY E3 B 6"), "ERROR");
        has(run(e, "EMERGENCY E3 B 4x"), "ERROR");
        has(run(e, "ROUTE A X"), "UNREACHABLE");
        has(run(e, "COMPLETE missing"), "ERROR");
    }
    {
        Engine e;
        init(e);
        for (auto s : {"VEHICLE V1 A R", "VEHICLE V2 D R", "PACKAGE P0 X", "PACKAGE P1 C", "PACKAGE P2 B", "ROUTINE R0 P0", "ROUTINE R1 P1", "ROUTINE R2 P2", "EMERGENCY E0 A 5"})
            has(run(e, s), "OK");
        has(run(e, "DELETE_PACKAGE P0"), "ERROR");
        has(run(e, "PACKAGE P0 X"), "ERROR duplicate");
        has(run(e, "DISPATCH"), "ASSIGNED R1 V2 cost=2");
        has(run(e, "FRONT"), "R0");
        has(run(e, "DISPATCH"), "ASSIGNED R2 V1 cost=2");
        has(run(e, "CANCEL R0"), "CANCELLED R0");
        has(run(e, "FRONT"), "EMPTY");
        has(run(e, "DELETE_PACKAGE P0"), "OK");
    }
    {
        Engine e;
        has(run(e, "VERTEX A"), "OK");
        has(run(e, "VERTEX A"), "ERROR duplicate");
        has(run(e, "VERTEX B"), "OK");
        has(run(e, "ROAD A B -1"), "ERROR");
        has(run(e, "ROAD A B 3"), "OK");
        has(run(e, "ROAD B A 3"), "ERROR duplicate");
        has(run(e, "START"), "OK");
        has(run(e, "CLOSE A B"), "OK");
        has(run(e, "ROUTE A B"), "UNREACHABLE");
        has(run(e, "REOPEN A B"), "OK");
        has(run(e, "ROUTE A B"), "cost=3 path=A-B");
        has(run(e, "VEHICLE V A B"), "OK");
        has(run(e, "WINDOWS V W3 3 5 W1 0 2 W2 2 3 W4 0 6"), "WINDOWS count=3 W1 W2 W3");
        has(run(e, "WINDOWS V Z 0 2 A 0 2 B 2 4"), "WINDOWS count=2 A B");
        has(run(e, "WINDOWS V"), "WINDOWS count=0");
        has(run(e, "WINDOWS V W 3 2"), "ERROR");
    }
    cout << "All 8 test groups passed.\n";
}
