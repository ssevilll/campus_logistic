# Campus Logistics and Emergency Dispatch Engine — reference implementation


## Team metadata 

- Group: 10
- Language: C++17
- Sevil Babayeva — 23860
- Nargiz Mammadzada — 8966
- Ilaha Mustafazada — 23470


## Build and run

Requires a C++17 compiler; no external libraries. From the extracted directory:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic -O2 main.cpp Common.cpp Models.cpp BST.cpp Roster.cpp FIFO.cpp Heap.cpp Graph.cpp Audit.cpp Engine.cpp -o clede
./clede < sample.txt
./clede
```

On Windows with MinGW and PowerShell (run from the extracted directory):

```powershell
g++ -std=c++17 main.cpp Common.cpp Models.cpp BST.cpp Roster.cpp FIFO.cpp Heap.cpp Graph.cpp Audit.cpp Engine.cpp -o main.exe
.\main.exe
Get-Content sample.txt | .\main.exe
g++ -std=c++17 tests.cpp Common.cpp Models.cpp BST.cpp Roster.cpp FIFO.cpp Heap.cpp Graph.cpp Audit.cpp Engine.cpp -o tests.exe
.\tests.exe
```

Compile the application and tests separately because each has its own `main()` function. Compiling only `main.cpp` is no longer sufficient.

## Commands

One whitespace-separated command per line, uppercase command names, case-sensitive nonempty IDs without whitespace. Blank lines and lines whose first token starts with `#` are ignored; EOF exits. IDs are unique within their entity type, and deleted package/vehicle IDs may be reused; request IDs cannot be reused. Comparisons use lexicographic string order. Roads are undirected, weights are integers from 0 through 2147483647. Self-loops and parallel roads are rejected. After START the vertex and road topology is frozen; only edge availability may change. Vehicle insertion is allowed before or after START. Busy vehicles cannot be deleted. Package destination is copied to routine request at creation; the specification does not restrict multiple requests referencing one package. A vehicle becomes busy only on assignment, and returns to available on completion. Existing assignments are not interrupted by new requests or road closures. Errors consume event numbers but do not intentionally mutate domain state.

| Command | Meaning |
|---|---|
| VERTEX id | Add a vertex during initialization |
| ROAD from to weight | Add undirected road during initialization |
| START | Freeze topology and begin simulation |
| VEHICLE id vertex R/E/B | Add routine/emergency/both capable vehicle |
| DELETE_VEHICLE id | Remove available vehicle |
| FIND_VEHICLE id / VEHICLES | Inspect one/all vehicles |
| PACKAGE id destination | Insert package in BST |
| FIND_PACKAGE id / PACKAGES | Find package / list packages in key order |
| DELETE_PACKAGE id | Delete unreferenced package |
| ROUTINE id package | Enqueue routine request |
| EMERGENCY id destination urgency | Insert emergency request (1–5) |
| FRONT / TOP | Inspect routine front / emergency root |
| DISPATCH | Assign one serviceable request |
| COMPLETE id | Finish assigned request |
| CANCEL id | Cancel pending request |
| REQUEST id / REQUESTS | Inspect one/all requests |
| ROUTE from to | Show shortest cost and path or UNREACHABLE |
| AUDIT | Show append-only event history including this audit command |
| CLOSE from to / REOPEN from to | Bonus B-2: change edge availability |
| WINDOWS vehicle [id start end]... | Bonus B-4: select maximum compatible service windows |

## Design notes

The BST uses node links and successor replacement for two-child deletion. Roster is singly linked; audit is doubly linked and append-only. The custom FIFO stores pending request pointers in an array in arrival order; arbitrary cancellation preserves the relative order of the others. Its front is O(1), removal is O(n). The binary max heap is array-backed with custom sift-up/down. Dispatcher scans a heap copy in priority order to preserve skipped emergencies, then checks routine requests in FIFO order. Request objects are held by owning pointers so queue and heap references remain stable. Dijkstra uses an adjacency list and a linear scan of distances, O(V²+E) excluding string-to-index lookup, with nonnegative weights. Equal-distance vertices are settled by lexicographic ID; the first discovered equal-cost predecessor is kept. The dispatcher chooses a shortest reachable vehicle, breaking cost ties by lexicographic vehicle ID. The reference scenario must assign E1 to V1 at cost 7 along A-B-C-D; after completion, V1 is at D and R1 remains pending.

## Bonus demonstrations implemented (not claimed for course credit)

B-2 Dynamic road closures: after the sample, run `CLOSE C D`, `ROUTE A D` (cost 9), `CLOSE B D`, `ROUTE A D` (UNREACHABLE), `REOPEN C D`, `ROUTE A D` (cost 7).

B-4 Greedy service windows: `WINDOWS V1 W1 0 2 W2 2 3 W3 3 5 W4 0 6` selects W1 W2 W3. Intervals are half-open [start,end), nonnegative integer endpoints, end > start. Sort by earliest finish, then earliest start, then interval ID. Touching endpoints are compatible. This is a standalone planning command for one existing vehicle, not a change to live dispatch state.

## Tests

```sh
g++ -std=c++17 -Wall -Wextra -pedantic -O2 tests.cpp Common.cpp Models.cpp BST.cpp Roster.cpp FIFO.cpp Heap.cpp Graph.cpp Audit.cpp Engine.cpp -o tests
./tests
```

The tests exercise BST deletion, linked roster, FIFO and heap operations, Dijkstra including zero weight, the reference scenario, skipped and equal-priority emergencies, FIFO bypass, vehicle cost/tie rules, duplicates, malformed commands, invalid transitions, audit recording, closures, and greedy windows. A failed assertion terminates with a nonzero exit status. Tests use standard assertions; do not compile with `-DNDEBUG`.

## Files

- main.cpp — console entry point only
- Common.h / Common.cpp — shared numeric type, infinity constant, validation helper
- Models.h / Models.cpp — package, vehicle and request data types and state names
- BST.h / BST.cpp — package binary search tree
- Roster.h / Roster.cpp — vehicle singly linked list
- FIFO.h / FIFO.cpp — routine request queue
- Heap.h / Heap.cpp — emergency priority heap
- Graph.h / Graph.cpp — adjacency list, Dijkstra routing and road closures
- Audit.h / Audit.cpp — append-only doubly linked audit list
- Engine.h / Engine.cpp — command processing, dispatch, state transitions and service windows
- tests.cpp — executable unit and integration tests
- sample.txt — reference scenario
- README.md — this file