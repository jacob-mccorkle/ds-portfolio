
#include <iostream>
#include <vector>
#include "Graph.h"

using namespace std;

// Print a vector of integers
void printVector(const vector<int>& values)
{
    for (int value : values)
    {
        cout << value << " ";
    }
    cout << endl;
}

int main()
{
    cout << "===== GRAPH TESTING =====" << endl;

    // --------------------------------
    // Test 1: Constructor and addVertex
    // --------------------------------

    Graph graph;

    cout << "\nTest 1: Adding Vertices" << endl;

    for (int i = 0; i < 6; i++)
    {
        cout << "Added vertex: " << graph.addVertex() << endl;
    }

    // --------------------------------
    // Test 2: addEdge
    // --------------------------------

    cout << "\nTest 2: Adding Edges" << endl;

    graph.addEdge(0, 1, 4);
    graph.addEdge(1, 2, 3);
    graph.addEdge(0, 3, 2);
    graph.addEdge(1, 4, 5);
    graph.addEdge(2, 5, 1);
    graph.addEdge(3, 4, 2);
    graph.addEdge(4, 5, 3);

    cout << "Edges added successfully." << endl;

    // --------------------------------
    // Test 3: BFS
    // --------------------------------

    cout << "\nTest 3: Breadth-First Search" << endl;

    vector<int> bfsResult = graph.bfs(0);

    cout << "BFS starting at vertex 0: ";
    printVector(bfsResult);

    // --------------------------------
    // Test 4: DFS
    // --------------------------------

    /*
    cout << "\nTest 4: Depth-First Search" << endl;

    vector<int> dfsResult = graph.dfs(0);

    cout << "DFS starting at vertex 0: ";
    printVector(dfsResult);
    */

    // --------------------------------
    // Test 5: Dijkstra
    // --------------------------------

    /*
    cout << "\nTest 5: Dijkstra's Algorithm" << endl;

    vector<int> distances = graph.dijkstra(0);

    cout << "Shortest distances from vertex 0: ";
    printVector(distances);
    */

    // --------------------------------
    // Test 6: isConnected
    // --------------------------------

    /*
    cout << "\nTest 6: Graph Connectivity" << endl;

    if (graph.isConnected())
    {
        cout << "Graph is connected." << endl;
    }
    else
    {
        cout << "Graph is NOT connected." << endl;
    }
    */

    // --------------------------------
    // Test 7: mergeSort
    // --------------------------------

    /*
    cout << "\nTest 7: Merge Sort" << endl;

    vector<int> numbers = {12, 4, 9, 1, 15, 3, 7, 2};

    cout << "Before sorting: ";
    printVector(numbers);

    graph.mergeSort(numbers);

    cout << "After sorting: ";
    printVector(numbers);
    */

    // --------------------------------
    // Test 8: Invalid BFS starting vertex
    // --------------------------------

    cout << "\nTest 8: Invalid Starting Vertex" << endl;

    vector<int> invalidResult = graph.bfs(-1);

    cout << "BFS with invalid start: ";
    printVector(invalidResult);

    cout << "\n===== TESTING COMPLETE =====" << endl;

    return 0;
}
