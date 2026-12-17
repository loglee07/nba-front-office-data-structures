# NBA Front Office Roster and Trade Decision Tool

CS 210 Final Project, Project 1 checkpoint. C++17, standard library only.

## Problem statement

NBA front offices need to organize player information, find players quickly, rank
available free agents, evaluate roster decisions, and examine possible trade
relationships. This command-line program is a simplified version of that workflow,
built from the data structures studied in CS 210.

## Intended users

- Front office staff who compare players and test roster ideas
- Scouts who submit players for review
- CS 210 students and instructors who want to see each data structure in use

## Features

- Load teams, players, and trade connections from a text file
- Find a player by ID
- Sign, release, and trade players, with a 15-player roster limit
- Keep a transaction history for each team
- Undo the most recent roster change
- Process scouting and trade-evaluation requests in arrival order
- List players by overall rating or within a rating range
- Rank free agents by priority score
- Find teams connected through trade compatibility

Team names are real. Every player, rating, salary, and compatibility score in
`sample_data.txt` is fictional.

## Build and run

You need `g++` (or Clang) with C++17 support and `make`. Run these commands from the
project folder:

```bash
make
./nba_tool
```

To load a different file, pass its path: `./nba_tool my_data.txt`. The file format is
described at the top of `sample_data.txt`.

Without `make`:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o nba_tool
./nba_tool
```

## Test

One command builds and runs all 19 tests:

```bash
make test
```

Without `make`:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/tests.cpp Player.cpp Team.cpp PlayerDatabase.cpp RosterHistory.cpp RatingTree.cpp FreeAgentHeap.cpp TradeNetwork.cpp TradeRequest.cpp RosterManager.cpp -o run_tests
./run_tests
```

The test program prints `[PASS]` or `[FAIL]` for each test and exits with code 1 if
anything fails. `make clean` removes the compiled programs.

## Data structures

| Structure | Where | Role |
|---|---|---|
| Vector | `PlayerDatabase.h`, `Team.h` | The complete player dataset, and each team's current roster |
| Linked list | `RosterHistory.h/.cpp` | Each team's transaction history, oldest first |
| Stack | `RosterManager.h/.cpp` (`undoStack_`) | Recent roster changes, so the newest one can be undone |
| Queue | `RosterManager.h/.cpp` (`requests_`) | Scouting and trade requests waiting to be processed |
| Hash table | `PlayerDatabase.h/.cpp` (`indexById_`) | Finds a player by unique ID |
| Binary search tree | `RatingTree.h/.cpp` | Orders players by overall rating and answers range searches |
| Heap | `FreeAgentHeap.h/.cpp` | Returns the highest-priority free agent first |
| Graph | `TradeNetwork.h/.cpp` | Teams and the trade compatibility between them |

The linked list, binary search tree, and heap are written by hand. The stack, queue,
and hash table use `std::stack`, `std::queue`, and `std::unordered_map`. The graph is
an adjacency list built from `unordered_map` and `vector`.

**Vector.** `PlayerDatabase` keeps every player in one `vector<Player>`. Each `Team`
also has a `vector<Player>` of current players. All roster changes go through
`RosterManager`, which updates both.

**Linked list.** Each `Team` owns a `RosterHistory`, a singly linked list. New
transactions go at the tail, and traversal from the head prints them oldest first. The
history is a permanent log, so undoing a change adds an `UNDO` entry instead of
erasing the original.

**Stack.** Each successful sign, release, or trade is pushed. `undoLast()` takes the
top transaction and reverses it. Last in, first out is the correct order for undo.

**Queue.** Requests are handled first in, first out, so no request jumps ahead.

- A *scouting request* recommends a player whose rating is above the team's average.
- A *trade request* is recommended only if the teams' direct compatibility is at least
  5, the salaries are within $5M, and the team loses no more than 3 points of priority
  score.

**Hash table.** The `unordered_map` stores `player ID -> index in the vector`, so a
lookup does not scan the whole dataset. `RosterManager` uses a second one to find a
team by name.

**Binary search tree.** Nodes are ordered by rating, and ties are ordered by player ID.
In-order traversal visits players from lowest to highest rating. A range search skips
subtrees that cannot contain a match. Nodes store only the player ID, so a trade never
makes the tree out of date.

**Heap.** This is a binary max-heap stored in a vector. It is rebuilt from the current
free agents each time a ranking is requested, so signed players never appear. The score
is:

```text
priority = overall + 0.5 * (years under age 30) - 0.3 * (salary in $ millions)
```

**Graph.** Each team is a vertex. Each undirected edge has a compatibility weight from
1 to 10. `connectedTeams()` runs a breadth-first search (BFS) and reports how many
steps away each team is. It can ignore edges below a minimum weight, which shows only
strong trade relationships.

### Other source files

- `Player.h/.cpp`: one player record and its priority score
- `Team.h/.cpp`: one team's roster, payroll, average rating, and history
- `TradeRequest.h/.cpp`: the request and result records used with the queue
- `RosterManager.h/.cpp`: connects the structures and keeps them in sync
- `main.cpp`: the end-to-end demonstration
- `tests/tests.cpp`: the tests

## Time and space complexity

| Operation | Time | Extra space |
|---|---|---|
| Hash table: find a player by ID | O(1) average, O(n) worst | O(1) |
| Linked list: insert at tail | O(1) | O(1) |
| Linked list: traverse | O(t) | O(t) for the returned lines |
| Stack: push, pop | O(1) | O(1) |
| Queue: enqueue, dequeue | O(1) | O(1) |
| BST: insert | O(log n) average, O(n) worst | O(1) |
| BST: in-order traversal | O(n) | O(h) recursion + O(n) result |
| BST: range search | O(h + k) | O(h) recursion + O(k) result |
| Heap: insert | O(log f) | O(1) |
| Heap: remove highest priority | O(log f) | O(1) |
| Heap: read highest priority | O(1) | O(1) |
| Heap: build the free agent ranking | O(n + f log f) | O(f) |
| Graph: BFS | O(V + E) average | O(V) |
| Roster: find or remove a player on a team | O(r) | O(1) |

- `n` = players, `t` = transactions in one team's history, `f` = free agents
- `h` = tree height, `k` = players in the rating range, `r` = players on one roster
  (at most 15)
- `V` = teams, `E` = connections between teams

Notes:

- The tree does not balance itself. Its height is about log n when ratings arrive in
  mixed order, but it becomes n if players are inserted in sorted order.
- The program never calls a sort function. In-order traversal gives rating order in
  O(n) once the tree is built. Removing every player from the heap gives priority order
  in O(f log f), which is the idea behind heap sort.
- Storage is O(n) for the vector, hash table, and tree, and O(V + E) for the graph.

## Example output

This is the complete output of `./nba_tool`:

```text
NBA FRONT OFFICE ROSTER AND TRADE DECISION TOOL

=== STEP 1: Load players and teams (vector) ===
Loaded 14 players.
Boston Celtics roster (2 players, payroll $36.5M, average OVR 81.5)
  #101 Marcus Bell      PG  age 27  OVR 84  $22.0M  Boston Celtics
  #102 Andre Whitlock   C   age 31  OVR 79  $14.5M  Boston Celtics
Utah Jazz roster (0 players, payroll $0.0M, average OVR 0.0)
  (empty)

=== STEP 2: Add players to a team roster (vector) ===
Sign player #203 to Utah Jazz: success
Sign player #204 to Utah Jazz: success
Utah Jazz roster (2 players, payroll $10.0M, average OVR 75.0)
  #203 Eli Vaughn       PG  age 21  OVR 73  $2.0M  Utah Jazz
  #204 Nate Coleman     C   age 29  OVR 77  $8.0M  Utah Jazz

=== STEP 3: Search for a player by ID (hash table) ===
Search for ID 105: FOUND #105 Chris Navarro    PG  age 28  OVR 85  $24.0M  Miami Heat
Search for ID 999: NOT FOUND

=== STEP 4: Record a trade (linked list + stack) ===
Trade player #101 for player #105: success
Boston Celtics history, oldest first:
  -> TRADE: Marcus Bell (Boston Celtics) for Chris Navarro (Miami Heat)
Utah Jazz history, oldest first:
  -> SIGN: Eli Vaughn joins Utah Jazz
  -> SIGN: Nate Coleman joins Utah Jazz
Transactions on the undo stack: 3
Boston Celtics roster (2 players, payroll $38.5M, average OVR 82.0)
  #102 Andre Whitlock   C   age 31  OVR 79  $14.5M  Boston Celtics
  #105 Chris Navarro    PG  age 28  OVR 85  $24.0M  Boston Celtics

=== STEP 5: Undo the most recent transaction (stack) ===
UNDO TRADE: Marcus Bell (Boston Celtics) for Chris Navarro (Miami Heat)
Transactions on the undo stack: 2
Boston Celtics roster (2 players, payroll $36.5M, average OVR 81.5)
  #102 Andre Whitlock   C   age 31  OVR 79  $14.5M  Boston Celtics
  #101 Marcus Bell      PG  age 27  OVR 84  $22.0M  Boston Celtics
Boston Celtics history, oldest first:
  -> TRADE: Marcus Bell (Boston Celtics) for Chris Navarro (Miami Heat)
  -> UNDO TRADE: Marcus Bell (Boston Celtics) for Chris Navarro (Miami Heat)

=== STEP 6: Process requests in arrival order (queue) ===
Requests waiting: 3
SCOUT: Boston Celtics wants a report on player #201
  Omar Whitfield (SG, OVR 82, priority score 76.6) vs. team average 81.5
  RECOMMENDED
TRADE CHECK: Boston Celtics offers player #101 for player #105
  Marcus Bell for Chris Navarro: compatibility 8/10, salary gap $2.0M, value change -0.1
  RECOMMENDED
TRADE CHECK: Boston Celtics offers player #101 for player #103
  Marcus Bell for Theo Ramsey: compatibility 3/10, salary gap $8.0M, value change +3.1
  NOT RECOMMENDED
Requests waiting: 0

=== STEP 7: Players by overall rating (binary search tree) ===
In-order traversal, lowest to highest:
  #203 Eli Vaughn       PG  age 21  OVR 73  $2.0M  Utah Jazz
  #106 Darius Cole      PF  age 33  OVR 74  $9.0M  Miami Heat
  #104 Jalen Ortiz      SG  age 22  OVR 76  $6.5M  New York Knicks
  #204 Nate Coleman     C   age 29  OVR 77  $8.0M  Utah Jazz
  #109 Reggie Foster    SF  age 29  OVR 78  $12.0M  Denver Nuggets
  #102 Andre Whitlock   C   age 31  OVR 79  $14.5M  Boston Celtics
  #202 Tyler Brooks     SF  age 23  OVR 79  $5.0M  Free Agent
  #107 Isaiah Grant     SG  age 25  OVR 81  $16.0M  Chicago Bulls
  #201 Omar Whitfield   SG  age 34  OVR 82  $18.0M  Free Agent
  #101 Marcus Bell      PG  age 27  OVR 84  $22.0M  Boston Celtics
  #105 Chris Navarro    PG  age 28  OVR 85  $24.0M  Miami Heat
  #110 Malik Stone      PF  age 30  OVR 86  $33.0M  Los Angeles Lakers
  #103 Theo Ramsey      SF  age 24  OVR 88  $30.0M  New York Knicks
  #108 Viktor Hale      C   age 26  OVR 91  $41.0M  Denver Nuggets
Range search, ratings 80 to 86:
  #107 Isaiah Grant     SG  age 25  OVR 81  $16.0M  Chicago Bulls
  #201 Omar Whitfield   SG  age 34  OVR 82  $18.0M  Free Agent
  #101 Marcus Bell      PG  age 27  OVR 84  $22.0M  Boston Celtics
  #105 Chris Navarro    PG  age 28  OVR 85  $24.0M  Miami Heat
  #110 Malik Stone      PF  age 30  OVR 86  $33.0M  Los Angeles Lakers

=== STEP 8: Highest-priority free agent (heap) ===
Top target: #202 Tyler Brooks     SF  age 23  OVR 79  $5.0M  Free Agent
Full ranking:
  score 81.0  #202 Tyler Brooks     SF  age 23  OVR 79  $5.0M  Free Agent
  score 76.6  #201 Omar Whitfield   SG  age 34  OVR 82  $18.0M  Free Agent

=== STEP 9: Connected trade partners (graph BFS) ===
BFS from Boston Celtics, compatibility 1 or higher:
  1 step(s): New York Knicks
  1 step(s): Miami Heat
  2 step(s): Chicago Bulls
  3 step(s): Denver Nuggets
  4 step(s): Los Angeles Lakers
BFS from Boston Celtics, compatibility 5 or higher:
  1 step(s): Miami Heat
  2 step(s): Chicago Bulls
  3 step(s): New York Knicks
  3 step(s): Denver Nuggets
BFS from Utah Jazz, compatibility 1 or higher:
  (no connected teams)

Demo complete.
```

## Limitations and future improvements

- The program runs a fixed demonstration. An interactive menu would let users enter
  their own searches and trades.
- Changes are not saved. A future version could write the rosters back to a file.
- Trades are one player for one player. Real trades involve several players and draft
  picks.
- The scoring and trade rules are simple and do not follow the real NBA salary cap.
- An undone transaction cannot be redone. A second stack would add this.
- The rating tree is not self-balancing, and it has no removal because players are
  never deleted and ratings do not change.
- The data file format does not support commas inside names.
