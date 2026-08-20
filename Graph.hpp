//========================================================
// Graph.hpp
// DATE: December 4th
// AUTHORS: Max Bonsteel, Liam Kaznelson, Bach Nguyen
// DESCRIPTION: Provides names of all members of the
// Graph class.
//========================================================

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <iostream>
#include <unordered_map>
#include <tuple>
#include "DoublyLinkedList.cpp"
using namespace std;


class Graph {
private:
    int Vsize;
    vector<DoublyLinkedList<int>*> adjList;
    vector<int> sorted;
    vector<int> ordered;
    
public:

            Graph(void);                           // Default constructor
            Graph(const Graph& other);              // Copy constructor
            Graph& operator=(Graph& other);   // Assignment operator
            ~Graph(void);                           // Destructor
    void    addEdge(int u, int v);                                // Add an edge (u, v)
    void    removeEdge(int u, int v);                             // Remove an edge (u, v)
    bool    edgeIn(int u, int v);                                 // Check if (u, v) exists
    void    deleteVertex(int u);                                  // Delete a vertex u
    void    addVertex(int u);   
    unordered_map<int, pair<int, int> > breadthFirstSearch(int s);
    void dfs_visit(int vertex, vector<bool>& visited, unordered_map<int, tuple<int, int, int>>& graph_dfs, int& time, vector<int>& finish_order);
    unordered_map<int, tuple<int, int, int>> depthFirstSearch(bool sort=false);
    vector<int> getOrdering(void);
    static Graph readFromSTDIN();
    int     getVSize(void);
};

#endif