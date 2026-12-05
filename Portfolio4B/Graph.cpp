#include "Graph.h"
#include <utility>
#include <stack>
#include <climits>
#include <algorithm>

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

bool Graph::isConnected()
{
    // Check if the graph is empty
    if (adjList.empty())
    {
        return false;
    }

    // Run BFS starting at vertex 0
    vector<int> result = bfs(0);

    // Check if BFS reached every vertex
    if (result.size() == adjList.size())
    {
        return true;
    }

    return false;
}

void Graph::mergeSort(vector<int>& arr)
{
    // Base case
    if (arr.size() <= 1)
    {
        return;
    }

    // Find the middle
    int middle = arr.size() / 2;

    // Create the two halves
    vector<int> left;
    vector<int> right;

    // Divide the original vector
    for (int i = 0; i < static_cast<int>(arr.size()); i++)
    {
        if (i < middle)
        {
            left.push_back(arr[i]);
        }
        else
        {
            right.push_back(arr[i]);
        }
    }

    // Recursively sort both halves
    mergeSort(left);
    mergeSort(right);

    // Initialize indexes
    int l = 0;
    int r = 0;
    int m = 0;

    // Merge the two sorted halves
    while (l < static_cast<int>(left.size()) &&
           r < static_cast<int>(right.size()))
    {
        if (left[l] < right[r])
        {
            arr[m] = left[l];
            l++;
        }
        else
        {
            arr[m] = right[r];
            r++;
        }

        m++;
    }

    // Copy remaining elements from left
    while (l < static_cast<int>(left.size()))
    {
        arr[m] = left[l];
        l++;
        m++;
    }

    // Copy remaining elements from right
    while (r < static_cast<int>(right.size()))
    {
        arr[m] = right[r];
        r++;
        m++;
    }
}

bool Graph::shortestPath(int start, int destination, vector<int>& path, int& totalDistance)
{
    int size = static_cast<int>(adjList.size());

    if (start < 0 || start >= size ||
        destination < 0 || destination >= size)
    {
        return false;
    }

    vector<int> distance(size, INT_MAX);
    vector<int> visited(size, 0);
    vector<int> previous(size, -1);

    distance[start] = 0;

    for (int count = 0; count < size; count++)
    {
        int current = -1;
        int minDistance = INT_MAX;

        for (int i = 0; i < size; i++)
        {
            if (visited[i] == 0 && distance[i] < minDistance)
            {
                minDistance = distance[i];
                current = i;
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

            if (visited[neighbor] == 0 &&
                newDistance < distance[neighbor])
            {
                distance[neighbor] = newDistance;
                previous[neighbor] = current;
            }
        }
    }

    if (distance[destination] == INT_MAX)
    {
        return false;
    }

    totalDistance = distance[destination];

    int current = destination;

    while (current != -1)
    {
        path.push_back(current);
        current = previous[current];
    }

    reverse(path.begin(), path.end());

    return true;
}

      
  



