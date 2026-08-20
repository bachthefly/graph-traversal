# CS 271 Project 4: "Graphs: Everything Everywhere All at Once"

## Project Overview
In this project, our group will attempt to implement the graph class as well as breadth-first search (BFS) and depth-first search (DFS).

Our group consists of 3 members: Liam Kaznelson, Max Bonsteel and myself, Bach Nguyen.

## Project Structure
The project consists of 8 files:

- __Graph.hpp__: The header file that contains the function definitions for the *Graph* class.
- __Graph.cpp__: The main file that contains the function implementations for the *Graph* class.
- __DoublyLinkedList.hpp__: The header file that contains the function definitions for the *DoublyLinkedList* class.
- __DoublyLinkedList.cpp__: The main file that contains the function implementations for the *DoublyLinkedList* class.
- __mytests.cpp__: The driver file that contains the test cases for our implementations of the hash map and set classes.
- __myGraph.txt__: The text file that contains the test case to be input for the *readFromSTDIN()* function.
- __customexceptions.hpp__: The file that contains implementations of the custom exceptions.
- __Makefile__: The makefile that compiles everything.

## Major Design Decisions
For our adjacency list to represent a graph, we decided to use a vector of doubly-linked lists.

Our second major design decision was to synchronize our indices for our graph to start from 1 to n (the number of vertices).

Other than that, we also implemented additional helper functions to help streamline the process and once again to clean up the code and avoid making it too long without needing it to be.

## Group Challenges
Our first major challenge was figuring out data structure to implement for our adjacency list. After considering several options, we decided to implement a vector of doubly-linked lists. We decided to go with this because it provides an efficient way to store and traverse the neighbors of each vertex while allowing dynamic resizing as the graph grows. The doubly-linked list ensures that insertions and deletions of edges are efficient, making it suitable for applications where the graph structure might change frequently. Additionally, this design balances memory usage and performance, ensuring scalability for large graphs.

Our second challenge was synchronizing the range and convention of indices across the class. Initially, we followed the standard coding convention, using indices ranging from 0 to n-1. However, after completing my implementation of BFS and DFS, I noticed that the results failed to display and access the last vertex at index n-1 when printed for verification. Upon revising my BFS and DFS code, I realized the issue stemmed from inconsistencies in how indices were managed throughout the codebase. To address this, we standardized our approach by consistently using vertex indices from 1 to n. Additionally, we initially performed most iterations using *Vsize*, which represents the number of vertices currently in the graph. However, since vertices can be removed, this approach proved problematic, as it ignored gaps in the adjacency list caused by removed vertices. To address this, we revised the implementation to iterate by the size of the adjacency list vector instead. With this change, we also had to include a check to confirm whether a vertex is valid or its corresponding entry in the adjacency list is a nullptr.

Our third challenge involved the declaration of the *readFromSTDIN()* function. We encountered segmentation faults whenever we attempted to compile the test cases that utilized this function. After investigating potential causes, we hypothesized that the issue arose from the function's interaction with the broader program context. To address this, we redefined *readFromSTDIN()* as a static function, which resolved the segmentation faults. We believe this change worked because declaring the function as static allowed it to operate independently of specific instances of the Graph class, avoiding conflicts with object states or member variables. 

## Individual Reflection
We did our best to divide the work fairly, making sure no one took on more than anyone else. In the end, each of us contributed to every part of the project.

On my part, I contributed to:
- Leading in implementing functions for the *Graph* class, especially for BFS and DFS implementations
- Writing test cases, testing by sanity checking, debugging the functions

For personal problems, I did not run into anything else other than the problems I mentioned above which we faced and tackled together as a whole.

## Known Issues
As far as we're concerned, our code passed all of our test cases and we were not running into any errors with our code in the end after resolving all of the problems mentioned above.

## Further Consideration
To implement a weighted graph, I would modify the adjacency list structure so that each vertex's list contains pairs of values. Each pair would consist of an integer representing a neighboring vertex and a double representing the edge's weight. For example, if vertex *u* has an edge to vertex *v* with a weight of 3.5, the adjacency list entry for *u* would include the pair (*v*,3.5). This design allows each edge to store its weight while maintaining the adjacency list's efficiency for graph traversal.

Regarding BFS and DFS, the current implementations focus solely on connectivity and sequence of traversal, meaning they do not currently account for edge weights. However, if the graph's purpose extends to weighted-specific applications, such as finding the shortest or longest paths, these algorithms would need to be adapted.

For BFS, a weighted variation like Dijkstra’s algorithm could replace the standard traversal logic. Instead of using a simple queue, a priority queue or min-heap would manage vertices based on their cumulative weights from the source, ensuring that the shortest-path priority is maintained.

Similarly, DFS might need adjustments if the weights influence the traversal order or if specific weight-related calculations are required. For example, tracking cumulative weights during traversal might be necessary if the goal is to identify paths with specific weight thresholds.

In both cases, the traversal process would involve additional logic to calculate and compare cumulative weights dynamically, expanding beyond the basic exploration of vertices and edges. These changes would ensure that the weighted graph's additional complexity is fully leveraged to meet application requirements.