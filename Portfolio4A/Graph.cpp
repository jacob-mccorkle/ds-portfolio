#include "Graph.h"
#include <utility>
#include <stack>
#include <climits>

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

vector<int> Graph::dfs(int start) {

  if (start < 0 || start >= static_cast<int>(adjList.size())) {
    return {};
  }

  vector<int> result;

  vector<int> visited(adjList.size(), 0);

  stack<int> s;

  visited[start] = 1;

  s.push(start);

  while (!s.empty()) {
    int current = s.top();

    s.pop();

    result.push_back(current);

    for (Edge edge : adjList[current]) {
      int neighbor = edge.destination;

      if (visited[neighbor] == 0) {
	visited[neighbor] = 1;

	s.push(neighbor);
      }
    }
  }
  return result;
}

vector<int> Graph::dijkstra(int start)
{
    if (start < 0 || start >= static_cast<int>(adjList.size()))
    {
        return {};
    }

    vector<int> distance(adjList.size(), INT_MAX);
    distance[start] = 0;

    vector<int> visited(adjList.size(), 0);

    
    for (int i = 0; i < static_cast<int>(adjList.size()); i++)
    {
        int minDistance = INT_MAX;
        int current = -1;

        
        for (int j = 0; j < static_cast<int>(adjList.size()); j++)
        {
            if (visited[j] == 0 && distance[j] < minDistance)
            {
                minDistance = distance[j];
                current = j;
            }
        }

        if (current == -1)
        {
            break;
        }

        visited[current] = 1;

	
        for (Edge edge : adjList[current])
        {
            int neighbor = edge.destination;

            int newDistance = distance[current] + edge.weight;

            if (visited[neighbor] == 0 && newDistance < distance[neighbor])
            {
                distance[neighbor] = newDistance;
            }
        }
    }

    return distance;
}       
    



