#include <iostream>
#include "Graph.cpp"
#include "customexceptions.hpp"
#include <tuple>
#include <queue>
#include <utility>
using namespace std;

void bfs_test() {
    cout << "Test for breadth-first search:" << endl;
    Graph test;
    test.addVertex(1);
    cout << "Adding vertex 1 to graph" << endl;
    test.addVertex(2);
    cout << "Adding vertex 2 to graph" << endl;
    test.addVertex(3);
    cout << "Adding vertex 3 to graph" << endl;
    test.addVertex(4);
    cout << "Adding vertex 4 to graph" << endl;
    test.addVertex(5);
    cout << "Adding vertex 5 to graph" << endl;
    test.addVertex(6);
    cout << "Adding vertex 6 to graph" << endl;
    //cout << "Test adding duplicate vertex" << endl;
    //test.addVertex(6);
    test.addEdge(1, 2);
    cout << "Adding edge between 1 and 2" << endl;
    test.addEdge(2, 5);
    cout << "Adding edge between 2 and 5" << endl;
    test.addEdge(1, 3);
    cout << "Adding edge between 1 and 3" << endl;
    unordered_map<int, pair<int, int>> bfs_map = test.breadthFirstSearch(1);
    for (auto val : bfs_map) {
        cout << "=========================" << endl;
        cout << "Vertex " << val.first << ":" << endl;
        cout << "Distance: " << val.second.first << ", Parent: " << val.second.second << endl;
        cout << "=========================" << endl;
    }
    cout << "remove vertex 2" << endl;
    test.deleteVertex(2);
    cout << "check if 1, 2 exists now that 2 gone" << endl;
    cout << test.edgeIn(1,2) << endl;
    cout << "remove vertex 6" << endl;
    test.deleteVertex(6);
    bfs_map = test.breadthFirstSearch(1);
    for (auto val : bfs_map) {
        cout << "=========================" << endl;
        cout << "Vertex " << val.first << ":" << endl;
        cout << "Distance: " << val.second.first << ", Parent: " << val.second.second << endl;
        cout << "=========================" << endl;
    }
    cout << "remove vertex not in graph (6)" << endl;
    test.deleteVertex(6);
    cout << "Adding edge (1, 4)" << endl;
    cout << "Vsize is : " << test.getVSize() << endl;
    test.addEdge(1,4);
    cout << "Vsize is : " << test.getVSize() << endl;
    cout << "check if edge (1,4) exists (1/0)" << endl;
    cout << test.edgeIn(1, 4) << endl;
    cout << "remove edge from 1 to 4" << endl;
    test.removeEdge(1, 4);
    cout << "add edges (3,4), (4,5)" << endl;
    test.addEdge(3,4);
    test.addEdge(4,5);
    cout << "final graph:" << endl;
    bfs_map = test.breadthFirstSearch(1);
    for (auto val : bfs_map) {
        cout << "=========================" << endl;
        cout << "Vertex " << val.first << ":" << endl;
        cout << "Distance: " << val.second.first << ", Parent: " << val.second.second << endl;
        cout << "=========================" << endl;
    }
    cout << endl;
}

void dfs_test() {
    cout << "Test for depth-first search:" << endl;
    Graph test;
    test.addVertex(1);
    cout << "Adding vertex 1 to graph" << endl;
    test.addVertex(2);
    cout << "Adding vertex 2 to graph" << endl;
    test.addVertex(3);
    cout << "Adding vertex 3 to graph" << endl;
    test.addVertex(4);
    cout << "Adding vertex 4 to graph" << endl;
    test.addVertex(5);
    cout << "Adding vertex 5 to graph" << endl;
    test.addVertex(6);
    cout << "Adding vertex 6 to graph" << endl;
    test.addEdge(1, 2);
    cout << "Adding edge between 1 and 2" << endl;
    test.addEdge(2, 5);
    cout << "Adding edge between 2 and 5" << endl;
    test.addEdge(1, 3);
    cout << "Adding edge between 1 and 3" << endl;
    test.addEdge(5,6);
    cout << "adding edge between 5 and 6" << endl;
    unordered_map<int, tuple<int, int, int>> dfs_map = test.depthFirstSearch(false);
    for (auto val : dfs_map) {
        cout << "=========================" << endl;
        cout << "Vertex " << val.first << ":" << endl;
        cout << "Discovery Time: " << std::get<0>(val.second) << endl;
        cout << "Finish Time: " << std::get<1>(val.second) << endl;
        cout << "Parent: " << std::get<2>(val.second) << endl;
        cout << "=========================" << endl;
    }
    cout << "removing vertex 4" << endl;
    test.deleteVertex(4);
    cout << "removing vertex 3" << endl;
    test.deleteVertex(3);
    dfs_map = test.depthFirstSearch(false);
    for (auto val : dfs_map) {
        cout << "=========================" << endl;
        cout << "Vertex " << val.first << ":" << endl;
        cout << "Discovery Time: " << std::get<0>(val.second) << endl;
        cout << "Finish Time: " << std::get<1>(val.second) << endl;
        cout << "Parent: " << std::get<2>(val.second) << endl;
        cout << "=========================" << endl;
    }
    cout << "now printing: Ordered" << endl;
    vector<int> Ordered = test.getOrdering();
    cout << "ordered size is : "<< Ordered.size() << endl;
    for(int i = 0; i < Ordered.size(); i++){
        cout << i << " : " <<Ordered[i] << endl;
        cout << "==" << endl;

    }
}

void readstdin_test() {
    Graph newGraph = Graph::readFromSTDIN();
    newGraph.addVertex(6);
    newGraph.addVertex(7);
    newGraph.addEdge(5, 6);
    newGraph.removeEdge(5, 6);
    newGraph.deleteVertex(6);
    unordered_map<int, pair<int, int>> bfs_map = newGraph.breadthFirstSearch(1);
    for (auto val : bfs_map) {
        cout << "=========================" << endl;
        cout << "Vertex " << val.first << ":" << endl;
        cout << "Distance: " << val.second.first << ", Parent: " << val.second.second << endl;
        cout << "=========================" << endl;
    }
}

int main() {
    bfs_test();
    dfs_test();
    readstdin_test();
    return 0;
}