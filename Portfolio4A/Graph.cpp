#include "Graph.h"
#include <utility>

Graph::Graph() {}


int Graph::addVertex() {

  adjList.push_back({});

  return adjList.size() - 1;
}

void Graph::addEdge(int u, int v, int weight) {

  if (u < 0 || u >= static_cast<int>(adjList.size()) || v < 0 || v >= static_cast<int>(adjList.size())) {
    return;
  }

  adjList[u].push_back({v, weight});

  adjList[v].push_back({u, weight});

}

vector<int> Graph::bfs(int start) {

  if (start < 0 || start >= static_cast<int>(adjList.size())) {
    return {};
  }

  vector<int> result;

  vector<int> visited(adjList.size(), 0);

  queue<int> q;

  visited[start] = 1;

  q.push(start);

  while (!q.empty()) {

    int current = q.front();
    q.pop();

    result.push_back(current);

    for (Edge edge : adjList[current]) {
      int neighbor = edge.destination;

    if (visited[neighbor] == 0) {

      visited[neighbor] = 1;

      q.push(neighbor);
    }
  }
  }
  return result;
  
}




