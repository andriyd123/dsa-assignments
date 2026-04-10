#include <iostream>
#include <climits>
#include <map>
#include <sstream>
#include <vector>

#include "graph.h"

////////////////////////////////////////////////////////////////////////////////
// This is 80 characters - Keep all lines under 80 characters                 //
////////////////////////////////////////////////////////////////////////////////

using namespace std;

// global variable - need better method, but works for testing
// used by graphVisitor
ostringstream graphOut;

// global variable for Djikstra
map<string, int> weight;
map<string, string> previous;

// OK or ERR for tests
template <typename T>
string isOK(const T& got, const T& expected) {
    if (got == expected) {
        return "OK: ";
    } else {
        cout << "    Got   " << got << "\n expected " << expected << endl;
        return "ERR: ";
    }
}

// visitor function - print out the vertex label
void display(const string& anItem) {
    cout << anItem << " ";
}

// visitor function - add the string to global variable graphOut
void graphVisitor(const string& anItem) {
    graphOut << anItem << " ";
}

// add the path to get to this vertex to global variable global variable
// [A B]
// previous is a map of vertexLabel prevVertexLabel
// need to process it in reverse to get the path
void graphCostDisplayPath(string vertex) {
    vector<string> v;
    auto prevIt = previous.find(vertex);
    while (prevIt != previous.end()) {
        v.push_back(prevIt->second);
        prevIt = previous.find(prevIt->second);
    }
    // v now has the path
    // oh, avoiding the joy of subtracting from unsigned int!
    int size = static_cast<int>(v.size());
    // return if we did we not go through any other vertex
    if (size <= 1) {
        return;
    }
    // add space between entries
    graphOut << "via [";
    // all entries except the first and last one in reverse
    // v[size-1] is the starting vertex, skipping it
    for (int i {size - 2}; i > 0; --i)
        graphOut << v[i] << " ";
    // add the second to last entry without space after it
    // last entry is the destination vertex, not needed
    if (size > 0)
        graphOut << v[0];
    graphOut << "] ";
}

// unreachable nodes should not even be in weight
// but if they are,
// skip them as they should have weight of INT_MAX
// C(8) via [A B]
// getting to C has a cost of 8, we can get to C via A->B->C
void graphCostDisplay() {
    graphOut.str("");
    for (auto it: weight) {
        int cost = it.second;
        if (cost == INT_MAX)
            continue;
        string vertex = it.first;
        graphOut << vertex << "(" << cost << ") ";
        graphCostDisplayPath(vertex);
    }
}

void testGraph0() {
    cout << "testGraph0" << endl;
    Graph g;
    g.readFile("graph0.txt");
    cout << isOK(g.getNumVertices(), 3) << "3 vertices" << endl;
    cout << isOK(g.getNumEdges(), 3) << "3 edges" << endl;

    graphOut.str("");
    g.depthFirstTraversal("A", graphVisitor);
    cout << isOK(graphOut.str(), "A B C "s) << "DFS" << endl;

    graphOut.str("");
    g.breadthFirstTraversal("A", graphVisitor);
    cout << isOK(graphOut.str(), "A B C "s) << "BFS" << endl;

    g.djikstraCostToAllVertices("A", weight, previous);
    graphCostDisplay();
    cout << isOK(graphOut.str(), "B(1) C(4) via [B] "s)
         << "Djisktra" << endl;
}

void testGraph1() {
    cout << "testGraph1" << endl;
    Graph g;
    g.readFile("graph1.txt");
    cout << isOK(g.getNumVertices(), 10) << "10 vertices" << endl;
    cout << isOK(g.getNumEdges(), 9) << "9 edges" << endl;

    graphOut.str("");
    g.depthFirstTraversal("A", graphVisitor);
    cout << isOK(graphOut.str(), "A B C D E F G H "s) << "DFS" << endl;

    graphOut.str("");
    g.breadthFirstTraversal("A", graphVisitor);
    cout << isOK(graphOut.str(), "A B H C G D E F "s) << "BFS" << endl;

    g.djikstraCostToAllVertices("A", weight, previous);
    graphCostDisplay();
    cout << isOK(graphOut.str(),
                 "B(1) C(2) via [B] "s +
                 "D(3) via [B C] E(4) via [B C D] "s +
                 "F(5) via [B C D E] " +
                 "G(4) via [H] "s +
                 "H(3) "s)
         << "Djisktra" << endl;
}

void testGraph2() {
    Graph g;

    g.readFile("graph2.txt");
    cout << isOK(g.getNumVertices(), 21) << "21 vertices" << endl;
    cout << isOK(g.getNumEdges(), 24) << "24 edges" << endl;

    graphOut.str("");
    g.depthFirstTraversal("A", graphVisitor);
    cout << isOK(graphOut.str(), "A B E F J C G K L D H M I N "s)
         << "DFS from A" << endl;

    graphOut.str("");
    g.depthFirstTraversal("O", graphVisitor);
    cout << isOK(graphOut.str(), "O P R S T U Q "s)
         << "DFS from O" << endl;

    graphOut.str("");
    g.breadthFirstTraversal("A", graphVisitor);
    cout << isOK(graphOut.str(), "A B C D E F G H I J K L M N "s)
         << "BFS from A" << endl;

    graphOut.str("");
    g.breadthFirstTraversal("D", graphVisitor);
    cout << isOK(graphOut.str(), "D H I M N "s)
         << "BFS from D" << endl;

    graphOut.str("");
    g.depthFirstTraversal("U", graphVisitor);
    cout << isOK(graphOut.str(), "U "s)
         << "DFS from U" << endl;

    graphOut.str("");
    g.breadthFirstTraversal("U", graphVisitor);
    cout << isOK(graphOut.str(), "U "s)
         << "BFS from U" << endl;

    g.djikstraCostToAllVertices("O", weight, previous);
    graphCostDisplay();
    cout << isOK(graphOut.str(),
                 "P(5) Q(2) R(3) via [Q] S(6) via [Q R] " +
                 "T(8) via [Q R S] U(9) via [Q R S] "s)
         << "Djisktra O" << endl;
}

// Test a disconnected graph with multiple components
void testDisconnectedGraph() {
    cout << "Testing Disconnected Graph" << endl;
    Graph g;
    
    g.add("A", "B", 1);
    g.add("B", "C", 2);
    g.add("C", "A", 3);
    
    g.add("X", "Y", 4);
    g.add("Y", "Z", 5);
    g.add("Z", "X", 6);
    
    cout << isOK(g.getNumVertices(), 6) << "Six vertices" << endl;
    cout << isOK(g.getNumEdges(), 6) << "Six edges" << endl;
    
    graphOut.str("");
    g.depthFirstTraversal("A", graphVisitor);
    cout << "DFS from A: " << graphOut.str() << endl;
    
    graphOut.str("");
    g.depthFirstTraversal("X", graphVisitor);
    cout << "DFS from X: " << graphOut.str() << endl;
    
    // Test Dijkstra's algorithm 
    g.djikstraCostToAllVertices("A", weight, previous);
    cout << "Unreachable from A: " << (weight.count("X") == 0 ? "OK" : "ERROR") << endl;
}

// Test a graph with multiple paths between vertices
void testMultiplePaths() {
    cout << "Testing Multiple Paths" << endl;
    Graph g;
    
    g.add("A", "B", 10);
    g.add("A", "C", 5);
    g.add("B", "D", 5);
    g.add("C", "D", 10);
    
    // Test Dijkstra finds shortest path
    g.djikstraCostToAllVertices("A", weight, previous);
    cout << isOK(weight["D"], 15) << "Shortest path A->C->D = 15" << endl;
    
    std::string expected_prev = "C";
    cout << isOK(previous["D"], expected_prev) << "Path goes through C" << endl;
    
    // Verify path reconstruction
    string path = "D";
    string current = "D";
    while (previous.find(current) != previous.end()) {
        current = previous[current];
        path = current + "->" + path;
    }
    cout << "Path from A to D: " << path << endl;
}

// Test special cases with zero and INT_MAX weight edges
void testSpecialWeights() {
    cout << "Testing Special Weights" << endl;
    Graph g;
    
    g.add("A", "B", 0);
    g.add("B", "C", 0);
    g.add("C", "D", 5);
    
    g.djikstraCostToAllVertices("A", weight, previous);
    cout << isOK(weight["D"], 5) << "Path with zero weights A->B->C->D = 5" << endl;
    
    g.add("A", "E", 2);
    g.add("E", "D", 1);
    
    g.djikstraCostToAllVertices("A", weight, previous);
    cout << isOK(weight["D"], 3) << "New shortest path A->E->D = 3" << endl;
}

// Test invalid operations
void testEdgeCases() {
    cout << "Testing Invalid Operations" << endl;
    Graph g;
    
    cout << isOK(g.getNumVertices(), 0) << "Empty graph vertices" << endl;
    cout << isOK(g.getNumEdges(), 0) << "Empty graph edges" << endl;
    
    g.add("A", "A", 1);  
    cout << isOK(g.getNumVertices(), 1) << "Vertex A created" << endl;
    cout << isOK(g.getNumEdges(), 0) << "Self-loop rejected" << endl;
    
    g.add("B", "C", 5);
    g.add("B", "C", 10);  
    cout << isOK(g.getNumEdges(), 1) << "Duplicate edge rejected" << endl;
    cout << isOK(g.getEdgeWeight("B", "C"), 5) << "Original weight preserved" << endl;
    
    // Test non-existent paths
    cout << isOK(g.getEdgeWeight("A", "Z"), INT_MAX) << "Non-existent path" << endl;
    
    // Test traversals on empty components
    graphOut.str("");
    g.depthFirstTraversal("Z", graphVisitor);
    std::string empty_str = "";
    cout << isOK(graphOut.str(), empty_str) << "Empty traversal for non-existent start" << endl;
}

// Test a cyclic graph
void testCyclicGraph() {
    cout << "Testing Cyclic Graph" << endl;
    Graph g;
    
    g.add("A", "B", 1);
    g.add("B", "C", 2);
    g.add("C", "D", 3);
    g.add("D", "A", 4); 
    
    graphOut.str("");
    g.depthFirstTraversal("A", graphVisitor);
    cout << "DFS on cyclic graph: " << graphOut.str() << endl;
    
    g.djikstraCostToAllVertices("A", weight, previous);
    cout << "Shortest paths in cyclic graph:" << endl;
    for (const auto& w : weight) {
        cout << "  To " << w.first << ": cost " << w.second;
        if (previous.find(w.first) != previous.end()) {
            cout << " via " << previous[w.first];
        }
        cout << endl;
    }
}

int main() {
    testGraph0();
    testGraph1();
    testGraph2();

    // Additional tests
    testDisconnectedGraph();
    testMultiplePaths();
    testSpecialWeights();
    testEdgeCases();
    testCyclicGraph();
    return 0;
}
