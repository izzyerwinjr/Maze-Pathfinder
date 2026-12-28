# Maze Pathfinder

A C++ program that reads a maze from a text file and finds a path from the start to the end. It uses depth-first search with backtracking, built on my own Stack, Queue and Doubly Linked List classes.

## What I used
- C++ templates
- Custom data structures: Doubly Linked List, Stack and Queue
- Depth-first search with backtracking
- Linked grid of cells connected by pointers (North, East, South, West)
- Smart pointers (`std::unique_ptr`) for memory management
- Error checking for invalid map files

## Map format
Each map is a square grid of letters separated by spaces:

| Letter | Meaning |
| --- | --- |
| `S` | Start |
| `E` | End |
| `F` | Free (open square) |
| `B` | Blocked (wall) |

Example (`3x3map.txt`):
```
B F E
B F B
S F B
```

A map must be square and have exactly one `S` and one `E`.

## How it works
1. **Reading the map:** each letter is added to a Queue, then the program checks that the map is square and has one start and one end.
2. **Building the grid:** each square becomes a Cell object linked to its North, East, South and West neighbors.
3. **Finding the path:** starting at `S`, the program pushes each move onto a Stack. It tries North, East, South, then West, skipping walls and squares it has already visited.
4. **Backtracking:** at a dead end it pops the Stack to go back and removes that square from the path.
5. **Output:** it prints each move, then the map with the path marked `O` and all other squares `X`.

## Project files
| File | Purpose |
| --- | --- |
| `DoublyLinkedList.h` | Template doubly linked list |
| `Stack.h` | Stack built on the linked list (stores the path) |
| `Queue.h` | Queue built on the linked list (reads the map) |
| `Cell.h` | One square of the maze and its neighbors |
| `Map.h` | Loads the map file and links the cells |
| `Tracker.h` | Finds the path with backtracking |
| `main.cpp` | Runs the program |

## How to run it
```
g++ -std=c++17 -o maze main.cpp
./maze
```

## Example
For `3x3map.txt`:
```
Starting at: row: 2 col: 0 Type: S
Going East row: 2 col: 1 Type: F
Going North row: 1 col: 1 Type: F
Going North row: 0 col: 1 Type: F
Going East row: 0 col: 2 Type: E
Destination reached!

X O O
X O X
O O X
```

[Add a screenshot of the 10x10 maze being solved here]
