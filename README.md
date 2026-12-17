# NBA Roster Analyzer

CS 210 final project. A small command-line program written in C++17 with only the
standard library.

## Problem

NBA teams need to keep track of many players. They need to look up a player quickly,
compare players by rating, see who is available, and review scouting requests in a fair
order. This program does those jobs with a small sample dataset of 4 teams and 11
players. The team names are real, but the players, ratings, and team connections are
fictional.

## Intended users

- Coaches and front office staff who want to look up and compare players
- Scouts who submit players to review
- CS 210 students who want to see how each data structure can be used

## Completed Work

All of these features work. Every feature except 3 is checked by `tests.cpp`, and
feature 3 is shown in the sample run.

1. Add a player
2. Search for a player by ID
3. Display all players
4. Display players in rating order
5. Find the highest-rated available player (free agent)
6. Add and process scouting requests
7. Undo the most recent player addition
8. Display connected teams
9. Sort players by name and search by name
10. Reject bad input: invalid ratings, IDs, or names, duplicate IDs, and unknown teams

All eight data structures are implemented and used: vector, linked list, hash table,
stack, queue, binary search tree, heap, and graph. See
[Data Structures Used](#data-structures-used).

## Remaining Work

The planned features are finished. Possible future improvements:

- Let the user type in players and searches instead of running a fixed demonstration
- Load the sample data from a file and save changes
- Use a self-balancing tree

## Known Issues

- The binary search tree does not balance itself, so adding players in sorted rating
  order makes insertion O(n).
- Search by name needs the exact full name, including capital letters.
- If two players have the same name, search by name returns only one of them. Search by
  ID does not have this problem because IDs are unique.

## How to Build

You need `g++` or Clang with C++17 support. Run this command from the project folder.

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Algorithms.cpp Player.cpp Team.cpp PlayerDatabase.cpp RosterManager.cpp TeamGraph.cpp -o nba_roster
```

## How to Run

After building, run:

```bash
./nba_roster
```

The program needs no input. It runs an eleven-step demonstration and then exits.

## How to Run Tests

This command builds and runs every test:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests.cpp Algorithms.cpp Player.cpp Team.cpp PlayerDatabase.cpp RosterManager.cpp TeamGraph.cpp -o run_tests && ./run_tests
```

There are 11 tests: successful search, unsuccessful search, roster insertion, stack undo,
queue order, tree traversal, heap priority, graph traversal, merge sort, binary search,
and bad input.

## Data Structures Used

| Structure | Where | What it does | Why it fits |
|---|---|---|---|
| Vector | `PlayerDatabase` | Stores the complete player collection | Keeps players in the order they were added and is easy to loop through |
| Linked list | `Team` | Stores one team's roster | Adding a player is O(1), and removing one does not shift the others |
| Hash table (`unordered_map`) | `PlayerDatabase` | Finds a player by ID | Average O(1) search instead of checking every player |
| Stack | `RosterManager` | Remembers added players for undo | Undo needs the newest addition first |
| Queue | `RosterManager` | Holds scouting requests | Requests should be handled in the order they arrive |
| Binary search tree | `PlayerDatabase` | Keeps players in rating order | In-order traversal gives sorted players without a separate sort |
| Heap (`priority_queue`) | `PlayerDatabase` | Gives the highest-rated free agent | The best player is always on top, so reading it is O(1) |
| Graph | `TeamGraph` | Stores which teams are trade partners | Teams can have many connections, and BFS finds indirect ones |

The linked list and binary search tree are written by hand. The others use the standard
library.

- **Vector and hash table:** The vector holds the `Player` objects. The hash table maps
  each player ID to that player's index in the vector, so each player is stored there
  only once and a search does not have to check every player.
- **Linked list:** New players are inserted at the head, so a roster prints newest first.
- **Stack:** Each successful addition pushes the player's ID. Undo pops the top ID and
  removes that player from every structure.
- **Queue:** The request that arrived first is processed first.
- **Binary search tree:** Lower ratings go left, and equal or higher ratings go right.
  In-order traversal visits players from lowest to highest rating. Undo only removes the
  newest node, which is always a leaf, so the rest of the tree does not change.
- **Heap:** Only free agents are pushed, and the highest rating is always on top. A
  `priority_queue` can only remove its top item, so undoing a free agent rebuilds it.
- **Graph:** Each team keeps a list of its neighbors. Breadth-first search (BFS) finds
  every team that can be reached, starting with the closest.

## Algorithms Used

| Algorithm | Where | Why it fits |
|---|---|---|
| Merge sort | `Algorithms` | Sorts players by name in O(n log n), even in the worst case |
| Binary search | `Algorithms` | Finds a name in the sorted list without checking every player |
| In-order traversal | `PlayerDatabase` | Lists players in rating order |
| Breadth-first search | `TeamGraph` | Finds connected teams, nearest first |

## Big-O complexity

| Operation | Time |
|---|---|
| Search by ID (hash table) | O(1) average, O(n) worst |
| Display all players (vector) | O(n) |
| Insert into a roster (linked list) | O(1) |
| Display or remove from a roster (linked list) | O(r) |
| Push or pop (stack) | O(1) |
| Enqueue or dequeue (queue) | O(1) |
| Insert (binary search tree) | O(log n) average, O(n) worst |
| In-order traversal (binary search tree) | O(n) average |
| Insert (heap) | O(log f) |
| Read the highest-rated free agent (heap) | O(1) |
| Rebuild the heap when undoing a free agent | O(n + f log f) |
| BFS (graph) | O(V + E) average |
| Sort by name (merge sort) | O(n log n), with O(n) extra space |
| Search by name (binary search) | O(log n) |

Here `n` is the number of players, `r` is the number of players on one team, `f` is the
number of free agents, `V` is the number of teams, and `E` is the number of connections.
The tree's worst case happens when players are added in sorted rating order, because the
tree does not balance itself. The player structures use O(n) space, and the graph uses
O(V + E) space.

## Sample Run

This is the complete output of `./nba_roster`:

```text
NBA ROSTER ANALYZER

1. Create sample teams and players
Created 4 teams and 11 players

2. Add players to rosters (vector stores all players)
  #101 Marcus Bell, PG, rating 84, Celtics
  #102 Andre Whitlock, C, rating 79, Celtics
  #103 Theo Ramsey, SF, rating 88, Knicks
  #104 Jalen Ortiz, SG, rating 76, Knicks
  #105 Chris Navarro, PG, rating 85, Heat
  #106 Darius Cole, PF, rating 74, Heat
  #107 Viktor Hale, C, rating 91, Lakers
  #108 Malik Stone, PF, rating 86, Lakers
  #109 Omar Whitfield, SG, rating 82, Free Agent
  #110 Tyler Brooks, SF, rating 80, Free Agent
  #111 Eli Vaughn, PG, rating 73, Free Agent

3. Search by player ID (hash table)
Search for ID 105: #105 Chris Navarro, PG, rating 85, Heat
Search for ID 999: not found

4. Celtics roster, newest first (linked list)
  #102 Andre Whitlock, C, rating 79, Celtics
  #101 Marcus Bell, PG, rating 84, Celtics

5. Undo the latest player addition (stack)
Celtics after adding Isaiah Grant:
  #112 Isaiah Grant, SG, rating 81, Celtics
  #102 Andre Whitlock, C, rating 79, Celtics
  #101 Marcus Bell, PG, rating 84, Celtics
Celtics after undo:
  #102 Andre Whitlock, C, rating 79, Celtics
  #101 Marcus Bell, PG, rating 84, Celtics

6. Process scouting requests in order (queue)
  Celtics scouted #109 Omar Whitfield, SG, rating 82, Free Agent
  Heat scouted #110 Tyler Brooks, SF, rating 80, Free Agent
  Knicks scouted #107 Viktor Hale, C, rating 91, Lakers

7. Players from lowest to highest rating (binary search tree)
  #111 Eli Vaughn, PG, rating 73, Free Agent
  #106 Darius Cole, PF, rating 74, Heat
  #104 Jalen Ortiz, SG, rating 76, Knicks
  #102 Andre Whitlock, C, rating 79, Celtics
  #110 Tyler Brooks, SF, rating 80, Free Agent
  #109 Omar Whitfield, SG, rating 82, Free Agent
  #101 Marcus Bell, PG, rating 84, Celtics
  #105 Chris Navarro, PG, rating 85, Heat
  #108 Malik Stone, PF, rating 86, Lakers
  #103 Theo Ramsey, SF, rating 88, Knicks
  #107 Viktor Hale, C, rating 91, Lakers

8. Highest-rated free agent (heap)
  #109 Omar Whitfield, SG, rating 82, Free Agent

9. Teams connected to the Celtics (graph, BFS)
  Knicks
  Heat
  Lakers

10. Sort by name (merge sort), then search by name (binary search)
  #102 Andre Whitlock, C, rating 79, Celtics
  #105 Chris Navarro, PG, rating 85, Heat
  #106 Darius Cole, PF, rating 74, Heat
  #111 Eli Vaughn, PG, rating 73, Free Agent
  #104 Jalen Ortiz, SG, rating 76, Knicks
  #108 Malik Stone, PF, rating 86, Lakers
  #101 Marcus Bell, PG, rating 84, Celtics
  #109 Omar Whitfield, SG, rating 82, Free Agent
  #103 Theo Ramsey, SF, rating 88, Knicks
  #110 Tyler Brooks, SF, rating 80, Free Agent
  #107 Viktor Hale, C, rating 91, Lakers
Search for Jalen Ortiz: #104 Jalen Ortiz, SG, rating 76, Knicks
Search for Nobody Here: not found

11. Reject bad input (error handling)
  Player with duplicate ID 101: rejected
  Player with rating 150: rejected
  Player on unknown team: rejected
  Scouting request from unknown team: rejected
  Connection to unknown team: rejected
```
