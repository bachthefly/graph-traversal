//========================================================
// Graph.cpp
// DATE: December 4th
// AUTHORS: Max Bonsteel, Liam Kaznelson, Bach Nguyen
// DESCRIPTION: Provides function definitions for all of
// the methods contained within the Graph class.
//========================================================

#include "Graph.hpp"
#include "customexceptions.hpp"
#include <vector>
#include <queue>
#include <sstream>
#include <tuple>
using namespace std;

//================================================
// DEFAULT CONSTRUCTOR
// PARAMETERS: None
// DESCRIPTION: Initializes a variable of the
// Graph class
// RETURN: None
//================================================
Graph::Graph(void){
    Vsize = 0;
    adjList = vector<DoublyLinkedList<int>*>();
}

//================================================
// COPY CONSTRUCTOR
// PARAMETERS: const Graph &other
// DESCRIPTION: Copies one Graph instance into another
// RETURN: None
//================================================
Graph::Graph(const Graph &other){
    this->Vsize = other.Vsize;
    this->adjList.resize(other.adjList.size());
    for (size_t i = 0; i < other.adjList.size(); i++){
        if(other.adjList[i]){
            this->adjList[i] = new DoublyLinkedList<int>(*other.adjList[i]);
        }
        else{
            this->adjList[i] = nullptr;
        }
    }
    this->ordered = vector<int>(other.ordered);


}

//================================================
// DESTRUCTOR
// PARAMETERS: None
// DESCRIPTION: Destructor for Graph class
// class
// RETURN: None
//================================================
Graph::~Graph(void){
    size_t size = this->adjList.size();
    for(size_t i = 0; i < this->adjList.size(); i++){
            delete adjList[i];
        }
    }


//================================================
// OPERATOR=
// PARAMETERS: Graph &other
// DESCRIPTION: Sets current graph equal to
// inputted graph and returns reference
// RETURN: *this
//================================================
Graph& Graph::operator=(Graph &other){
    if(this == &other){
        return *this;
    }
    this->Vsize = other.Vsize;
    this->adjList.resize(other.adjList.size());
    for (size_t i = 0; i < other.adjList.size(); i++){
        if(other.adjList[i]){
            this->adjList[i] = new DoublyLinkedList<int>(*other.adjList[i]);
        }
        else{
            this->adjList[i] = nullptr;
        }
    }
    this->ordered = vector<int>(other.ordered);
    return *this;
}
//================================================
// addVertex
// PARAMETERS: one integer u
// DESCRIPTION: Adds a vertex u to the graph
// if u is not in the graph already. 
// RETURN: None
//================================================
void Graph::addVertex(int u){
    if(u < adjList.size() && adjList[u] != nullptr){      //if vertex already in adj list, 
        cout << "Vertex " << u << " is already in graph, not adding..." << endl; //error
    }else {
        if(u >= adjList.size()){ //resize adjlist if index out of range
            adjList.resize(u+1, nullptr);
        }
        adjList[u] = new DoublyLinkedList<int>;
        adjList[u]->append(u);
        Vsize++;
    }
}

//================================================
// deleteVertex
// PARAMETERS: one integer u
// DESCRIPTION: removes a vertex u and all 
// associated edges from the graph if u exists 
// RETURN: None
//================================================
void Graph::deleteVertex(int u){
    if(u+1 > adjList.size() ||(u+1 <= adjList.size() && adjList[u] == nullptr)){
        return; //if vertex doesn't exist, return
    }
    for(size_t i=0; i < adjList.size(); i++ ){ //else iterate through verticies
        if(adjList[i] != nullptr){ //if list not empty
            adjList[i]->removeV(u); //remove edge to u.
        }
    }
    delete adjList[u]; //delete edges from vertex and make null
    adjList[u] = nullptr;
    Vsize--;
}

//================================================
// edgeIn
// PARAMETERS: Two integers u, v
// DESCRIPTION: Returns true if (u,v) is an edge 
// in the graph, and false otherwise
// RETURN: A boolean
//================================================
bool Graph::edgeIn(int u, int v){
    if (u < 0 || u >= adjList.size() || v < 0 || v >= adjList.size()) { // range exception
        cout << "The value " << u << " and " << v << " are out of range." << endl;
        throw range_exception();
    }

    if (!adjList[u]){ 
        return false; 
    }

    for (int i = 0; i < adjList[u]->length(); i++) {
        if ((*adjList[u])[i] == v) {
            return true;
        }
    }
    return false; 
}

//================================================
// addEdge
// PARAMETERS: Two integers u, v
// DESCRIPTION: Adds an edge from vertex u to 
// vertex u if (u,v) is not in the graph
// RETURN: None
//================================================
void Graph::addEdge(int u, int v){
    if (u < 1 || u+1 > adjList.size() || v < 1 || v+1 > adjList.size()) {
        throw range_exception();
    }

    if (edgeIn(u, v) == false) {
        if (!adjList[u]) {
            adjList[u] = new DoublyLinkedList<int>();
        }
        adjList[u]->append(v);
    }
}     

//================================================
// removeEdge
// PARAMETERS: Two integers u, v
// DESCRIPTION: Removes the edge (u,v) if it is 
// in the graph. If (u,v) is not in the graph, 
// throw an edge exception
// RETURN: None
//================================================
void Graph::removeEdge(int u, int v){     
    if (edgeIn(u, v) == true){
        DoublyLinkedList<int>* list = adjList[u];
        for (int i = 0; i < list->length(); i++) {
            if ((*list)[i] == v) {
                list->remove(i);
                return;
            }
        }
    }
    else {
        throw edge_exception();
    }
}   

//================================================
// getOrdering
// PARAMETERS: None
// DESCRIPTION: Returns a copy of the ordered member
// RETURN: The ordered member
//================================================
vector<int> Graph::getOrdering(void){
   return ordered;
}

//================================================
// breadthFirstSearch
// PARAMETERS: int s for starting vertex
// DESCRIPTION: Performs BFS on a graph starting
// from vertex s
// RETURN: An unordered map where the keys are 
// vertices, with pairs for values with the first
// element is the vertex’s distance and the second
// element is the parent in the BFS exploration 
//================================================
unordered_map<int, pair<int, int>> Graph::breadthFirstSearch(int s){
    // Create a queue for BFS
    queue<int> q;

    // Vector to keep track which vertex has been visited
    vector<bool> visited(Vsize, false);

    // Map to keep track of distance and parent
    // Use -1 as the sentinel value for no distance/parents
    unordered_map<int, pair<int, int>> graph_bfs;
    for (int i = 1; i < adjList.size(); i++) {
        if(adjList[i] != nullptr){    //if vertex is valid
            graph_bfs[i] = {-1, -1};  // add to graph_bfs
        }
    }

    // Setting up values for the starting node
    graph_bfs[s] = {0, -1}; 
    visited[s] = true; 
    q.push(s);

    while (!q.empty()){
        // Dequeueing the first vertex of the queue
        int check_vertex = q.front();
        q.pop();

        // Iterating through the neighbors of the vertex
        DoublyLinkedList<int>* list = adjList[check_vertex];
        for (int i = 0; i < list->length(); i++) {
            int neighbor = (*list)[i];
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                graph_bfs[neighbor] = {(graph_bfs[check_vertex].first) + 1, check_vertex};
                q.push(neighbor);
            }
        }
    }

    return graph_bfs;
}

//================================================
// dfs_visit
// PARAMETERS: 
// - int check_vertex: 
// The current vertex being visited.
// - vector<bool>& visited: 
// Reference to a vector tracking visited vertices.
// - unordered_map<int, tuple<int, int, int>>& graph_dfs: 
// Reference to a map storing DFS data, where each 
// vertex maps to a tuple containing its discovery 
// time, finish time, and parent.
// - int& time: Reference to the current time, 
// incremented during the traversal.
// DESCRIPTION: Performs a recursive depth-first 
// search visit starting from the given vertex. 
// Updates the discovery time, finish time, and 
// parent information for each vertex visited.
// RETURN: None 
//================================================
void Graph::dfs_visit(int check_vertex, vector<bool>& visited, unordered_map<int, tuple<int, int, int>>& graph_dfs, int& time, vector<int>& finish_order){
    // Marking the vertex as visited and recording the discovery time
    visited[check_vertex] = true;
    time++;
    std::get<0>(graph_dfs[check_vertex]) = time;

    // Iterating through the neighbors of the vertex
    DoublyLinkedList<int>* list = adjList[check_vertex];
    for (int i = 0; i < list->length(); i++) {
        int neighbor = (*list)[i];
        if (!visited[neighbor]) {
            std::get<2>(graph_dfs[neighbor]) = check_vertex;
            dfs_visit(neighbor, visited, graph_dfs, time, finish_order);
        }
    }

    // Recording the finished time
    time++;
    std::get<1>(graph_dfs[check_vertex]) = time;

    // Add the vertex to the finish order
    finish_order.push_back(check_vertex);
}

//================================================
// depthFirstSearch
// PARAMETERS: Boolean sort
// DESCRIPTION: Performs DFS on a graph. If the 
// parameter sort is true, then the member ordered 
// should contain the result of computing the 
// topological ordering of the graph.
// RETURN: An unordered map where the keys are 
// vertices, with tuples for values with the first
// element is the discovery time, the second
// element is the finish time, and the third
// element is the parent in the DFS exploration
//================================================
unordered_map<int, tuple<int, int, int>> Graph::depthFirstSearch(bool sort){
    // Vector to keep track which vertex has been visited
    vector<bool> visited(adjList.size(), false);

    // Initializing time variable
    int time = 0;

    // Vector to track finish order
    vector<int> finish_order;

    // Map to keep track of time and parent
    // Use -1 as the sentinel value for no parents
    unordered_map<int, tuple<int, int, int>> graph_dfs;
    for (int i = 1; i < adjList.size(); i++) {
        if(adjList[i] != nullptr){
            graph_dfs[i] = {0, 0, -1}; 
        }
    }

    for (int i = 1; i <= Vsize; i++) {
        if (adjList[i] != nullptr && !visited[i]) {
            dfs_visit(i, visited, graph_dfs, time, finish_order);
        }
    }
    
    // If sort is true, compute the topological ordering
    if (sort) {
        ordered.clear();
        for (auto it = finish_order.rbegin(); it != finish_order.rend(); ++it) {
            ordered.push_back(*it);
        }
    }

    return graph_dfs;
};

//================================================
// readFromSTDIN
// PARAMETERS: None
// DESCRIPTION: Overwrite the current graph, 
// replacing it with one read from STDIN
// RETURN: None
//================================================
Graph Graph::readFromSTDIN() {
    Graph newGraph;
    string first_line;
    getline(cin, first_line);
    stringstream first(first_line);
    
    if ( first_line.empty() ) {
        cout << "Wrong format! Please format cin in the following way:" << endl
        << "n m" << endl << "u_1 v_1" << endl << "... ..." << endl << "u_m v_m" << endl;
        throw read_exception();
    }else {
        first >> newGraph.Vsize;
        int lines;
        first >> lines;
        for ( int i = 0; i < lines; i++ ) {
            int u_m, v_m;
            string line;
            getline(cin, line);
            stringstream edges(line);

            edges >> u_m >> v_m;

            cout << "Vertices: " << u_m << " and " << v_m << endl;
            newGraph.addVertex(u_m);
            newGraph.addVertex(v_m);
            cout << "Edge: " << "(" << u_m << ", " << v_m << ")" << endl;
            newGraph.addEdge(u_m, v_m);
        }
    }
    return newGraph;
}

//================================================
// getVSize
// PARAMETERS: None
// DESCRIPTION: returns Vsize for testing purposes
// RETURN: int vsize
//================================================
int Graph::getVSize(void){

    return Vsize;

}