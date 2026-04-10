#include <queue>
#include <climits>
#include <set>
#include <iostream>
#include <fstream>
#include <map>
#include <stack>
#include "graph.h"

/**
 * A graph is made up of vertices and edges
 * A vertex can be connected to other vertices via weighted, directed edge
 */


////////////////////////////////////////////////////////////////////////////////
// This is 80 characters - Keep all lines under 80 characters                 //
////////////////////////////////////////////////////////////////////////////////


/** constructor, empty graph */
Graph::Graph() {
    numberOfVertices = 0;
    numberOfEdges = 0;
}

/** destructor, delete all vertices and edges
    only vertices stored in map
    no pointers to edges created by graph */
Graph::~Graph() {
    for (auto& pair : vertices) {
        delete pair.second;
    }
    vertices.clear();
}

/** return number of vertices */
int Graph::getNumVertices() const {
    return numberOfVertices;
}

/** return number of vertices */
int Graph::getNumEdges() const {
    return numberOfEdges; 
}

/** add a new edge between start and end vertex
    if the vertices do not exist, create them
    calls Vertex::connect
    a vertex cannot connect to itself
    or have multiple edges to another vertex */
bool Graph::add(std::string start, std::string end, int edgeWeight) {
    Vertex* startVertex = findOrCreateVertex(start);
    // Create end vertex if it doesn't exist
    findOrCreateVertex(end); 
    
    if (startVertex->connect(end, edgeWeight)) {
        numberOfEdges++;
        return true;
    }
    
    return false;
}

/** return weight of the edge between start and end
    returns INT_MAX if not connected or vertices don't exist */
int Graph::getEdgeWeight(std::string start, std::string end) const {
    Vertex* startVertex = findVertex(start);
    
    if (startVertex == nullptr) {
        // No connection exists
        return INT_MAX;
    }
    
    int weight = startVertex->getEdgeWeight(end);
    
    if (weight < 0) {
        return INT_MAX;
    }
    
    return weight;
}

/** read edges from file
    the first line of the file is an integer, indicating number of edges
    each edge line is in the form of "string string int"
    fromVertex  toVertex    edgeWeight */
void Graph::readFile(std::string filename) {
    std::ifstream infile(filename);
    
    if (!infile) {
        std::cerr << "Error: unable to open file " << filename << std::endl;
        return;
    }
    
    int numEdges;
    infile >> numEdges;
    
    std::string start, end;
    int weight;
    
    for (int i = 0; i < numEdges; i++) {
        infile >> start >> end >> weight;
        add(start, end, weight);
    }
    
    infile.close();
}

/** depth-first traversal starting from startLabel
    call the function visit on each vertex label
    Time complexity: O(V + E) where V is vertices and E is edges */
void Graph::depthFirstTraversal(std::string startLabel, void visit(const std::string&)) {
    Vertex* startVertex = findVertex(startLabel);
    
    if (startVertex == nullptr) {
        return;
    }
    
    // Reset all vertices to unvisited before traversal
    unvisitVertices();
    depthFirstTraversalHelper(startVertex, visit);
}

/** breadth-first traversal starting from startLabel
    call the function visit on each vertex label 
    Time complexity: O(V + E) where V is vertices and E is edges */
void Graph::breadthFirstTraversal(std::string startLabel, void visit(const std::string&)) {
    Vertex* startVertex = findVertex(startLabel);
    
    if (startVertex == nullptr) {
        return;
    }
    
    unvisitVertices();
    breadthFirstTraversalHelper(startVertex, visit);
}

/** find the lowest cost from startLabel to all vertices that can be reached
    using Djikstra's shortest-path algorithm
    record costs in the given map weight
    weight["F"] = 10 indicates the cost to get to "F" is 10
    record the shortest path to each vertex using given map previous
    previous["F"] = "C" indicates get to "F" via "C"

    cpplint gives warning to use pointer instead of a non-const map
    which I am ignoring for readability 
    Computes shortest paths from a start vertex to all other reachable vertices
    Complexity: O(E log V), where E is number of edges, V is number of vertices */
void Graph::djikstraCostToAllVertices(std::string startLabel, std::map<std::string, int>& weight,
                                      std::map<std::string, std::string>& previous) {

    weight.clear();
    previous.clear();
    
    Vertex* startVertex = findVertex(startLabel);
    if (startVertex == nullptr) {
        return;
    }
    
    // Initialize all vertices with infinity distance except start
    for (auto& vertex : vertices) {
        if (vertex.first != startLabel) { 
            weight[vertex.first] = INT_MAX;
        }
    }
    
    // Priority queue stores pairs of (distance, vertex) sorted by distance
    std::priority_queue<std::pair<int, std::string>, 
                        std::vector<std::pair<int, std::string>>, 
                        std::greater<std::pair<int, std::string>>> pq;
    
    pq.push(std::make_pair(0, startLabel));
    
    std::set<std::string> processedVertices;
    std::map<std::string, int> distances;  
    distances[startLabel] = 0;
    
    // Main Dijkstra loop, process vertices in order of increasing distance
    while (!pq.empty()) {
        std::pair<int, std::string> top = pq.top();
        pq.pop();
        std::string v = top.second;
        
        if (processedVertices.find(v) != processedVertices.end()) {
            continue;
        }
        
        processedVertices.insert(v);
        
        Vertex* vertex = findVertex(v);
        if (vertex == nullptr) {
            continue;
        }
        
        // Process all neighbors of current vertex
        vertex->resetNeighbor();
        std::string u = vertex->getNextNeighbor();
        
        while (u != vertex->getLabel()) {
            int v2ucost = vertex->getEdgeWeight(u);
            
            // Get current distance to u or INT_MAX 
            int current = INT_MAX;
            auto dit = distances.find(u);
            if (dit != distances.end()) {
                current = dit->second;
            }
            
            // Only consider neighbors if current vertex has a valid distance
            int newDist = distances[v] + v2ucost;
            if (newDist < current) {
                distances[u] = newDist;
                
                if (u != startLabel) {
                    weight[u] = newDist;
                    previous[u] = v;
                }
                
                pq.push(std::make_pair(newDist, u));
            }
            
            u = vertex->getNextNeighbor();
        }
    }
}

/** helper for depthFirstTraversal 
    Recursively explores the graph in depth-first order
    Visits current vertex, then recursively visits all unvisited neighbors
    Use of recursion ensures backtracking after fully exploring each path */
void Graph::depthFirstTraversalHelper(Vertex* startVertex,
                                      void visit(const std::string&)) {
    visit(startVertex->getLabel());
    startVertex->visit();

    startVertex->resetNeighbor();
    std::string neighborLabel = startVertex->getNextNeighbor();
    
    while (neighborLabel != startVertex->getLabel()) {
        Vertex* neighbor = findVertex(neighborLabel);
        
        if (neighbor != nullptr && !neighbor->isVisited()) {
            depthFirstTraversalHelper(neighbor, visit);
        }
        
        neighborLabel = startVertex->getNextNeighbor();
    }                                    
}

/** helper for breadthFirstTraversal 
    Uses a queue to visit vertices in order of their distance from start
    Ensures vertices at distance k are visited before any at distance k+1
    Time complexity: O(V + E) */
void Graph::breadthFirstTraversalHelper(Vertex*startVertex,
                                        void visit(const std::string&)) {
    std::queue<Vertex*> vertexQueue;
    
    visit(startVertex->getLabel());
    startVertex->visit();
    vertexQueue.push(startVertex);
    
    while (!vertexQueue.empty()) {
        Vertex* currentVertex = vertexQueue.front();
        vertexQueue.pop();
        
        currentVertex->resetNeighbor();
        std::string neighborLabel = currentVertex->getNextNeighbor();
        
        while (neighborLabel != currentVertex->getLabel()) {
            Vertex* neighbor = findVertex(neighborLabel);
            
            if (neighbor != nullptr && !neighbor->isVisited()) {
                visit(neighbor->getLabel());
                neighbor->visit();
                vertexQueue.push(neighbor);
            }
            
            neighborLabel = currentVertex->getNextNeighbor();
        }
    }
}

/** mark all verticies as unvisited */
void Graph::unvisitVertices() {
    for (auto& pair : vertices) {
        pair.second->unvisit();
    }
}

/** find a vertex, if it does not exist return nullptr */
Vertex* Graph::findVertex(const std::string& vertexLabel) const {
    auto it = vertices.find(vertexLabel);
    
    if (it != vertices.end()) {
        return it->second;
    }
    
    return nullptr;
}

/** find a vertex, if it does not exist create it and return it */
Vertex* Graph::findOrCreateVertex(const std::string& vertexLabel) {
    Vertex* vertex = findVertex(vertexLabel);
    
    if (vertex == nullptr) {
        vertex = new Vertex(vertexLabel);
        vertices[vertexLabel] = vertex;
        numberOfVertices++;
    }
    
    return vertex;
}
