# Graph Traversal

A C++ implementation of a graph data structure with **breadth-first search (BFS)** and **depth-first search (DFS)** developed as part of **CS 271: Data Structures** at Denison University.

The graph is represented using an adjacency list implemented with a vector of doubly linked lists.

## Implementation

- **C++**
- Graph data structures
- Adjacency lists
- Doubly linked lists
- Breadth-first search (BFS)
- Depth-first search (DFS)
- Dynamic memory management
- Custom exception handling

## Design

The graph uses a **vector of doubly linked lists** to represent the neighbors of each vertex. This structure supports efficient traversal while allowing the graph to dynamically change as vertices and edges are added or removed.

The implementation also includes helper functions for graph construction, traversal, and input processing.

## Algorithms

### Breadth-First Search

BFS explores vertices level by level using a queue-based traversal.

### Depth-First Search

DFS explores each branch of the graph before backtracking to previously visited vertices.

## Project Structure

- `Graph.hpp` / `Graph.cpp` — Graph data structure and traversal algorithms
- `DoublyLinkedList.hpp` / `DoublyLinkedList.cpp` — Adjacency-list implementation
- `mytests.cpp` — Test cases and driver program
- `myGraph.txt` — Sample graph input
- `customexceptions.hpp` — Custom exception definitions
- `Makefile` — Build configuration

## Context

Developed as part of **CS 271: Data Structures** at Denison University.# g4project4

