
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <climits>
#include "Graph.h"

using namespace std;

bool loadCampus(Graph& graph,
                vector<string>& buildings,
                unordered_map<string, int>& buildingIDs)
{
    ifstream file("campus_map.txt");

    if (!file)
    {
        cout << "Could not open campus_map.txt\n";
        return false;
    }

    int buildingCount;
    file >> buildingCount;

    for (int i = 0; i < buildingCount; i++)
    {
        string name;
        file >> name;

        int id = graph.addVertex();

        buildings.push_back(name);
        buildingIDs[name] = id;
    }

    int edgeCount;
    file >> edgeCount;

    for (int i = 0; i < edgeCount; i++)
    {
        string from, to;
        int weight;

        file >> from >> to >> weight;

        if (buildingIDs.count(from) && buildingIDs.count(to))
        {
            graph.addEdge(buildingIDs[from],
                          buildingIDs[to], weight);
        }
    }

    cout << "Campus map loaded successfully.\n";
    cout << buildings.size() << " buildings loaded.\n";

    return true;
}

int main()
{
    Graph campus;

    vector<string> buildings;
    unordered_map<string, int> buildingIDs;

    if (!loadCampus(campus, buildings, buildingIDs))
    {
        return 1;
    }

    string command;

    cout << "\n===== CAMPUS NAVIGATION =====\n";

    cout << "Commands:\n";
    cout << "ROUTE <from> <to>\n";
    cout << "REACHABLE <from>\n";
    cout << "CONNECTED\n";
    cout << "NEAREST <from> <k>\n";
    cout << "EXIT\n";

    while (true)
    {
        cout << "\nEnter command: ";
        cin >> command;

        if (command == "EXIT")
        {
            cout << "Exiting navigation system.\n";
            break;
        }

        else if (command == "ROUTE")
        {
            string from, to;
            cin >> from >> to;

            if (!buildingIDs.count(from) ||
                !buildingIDs.count(to))
            {
                cout << "Invalid building name.\n";
                continue;
            }

            vector<int> path;
            int totalDistance = 0;

            bool found = campus.shortestPath(
                buildingIDs[from],
                buildingIDs[to],
                path,
                totalDistance
            );

            if (!found)
            {
                cout << "No route exists between these buildings.\n";
                continue;
            }

            cout << "Shortest route: ";

            for (int i = 0; i < static_cast<int>(path.size()); i++)
            {
                cout << buildings[path[i]];

                if (i < static_cast<int>(path.size()) - 1)
                {
                    cout << " -> ";
                }
            }

            cout << "\nTotal distance: " << totalDistance << "\n";
        }

        else if (command == "REACHABLE")
        {
            string from;
            cin >> from;

            if (!buildingIDs.count(from))
            {
                cout << "Invalid building name.\n";
                continue;
            }

            vector<int> result =
                campus.bfs(buildingIDs[from]);

            cout << "Reachable buildings:\n";

            for (int id : result)
            {
                cout << buildings[id] << "\n";
            }
        }

        else if (command == "CONNECTED")
        {
            if (campus.isConnected())
            {
                cout << "The campus graph is connected.\n";
            }
            else
            {
                cout << "The campus graph is not connected.\n";
            }
        }

        else if (command == "NEAREST")
        {
            string from;
            int k;

            cin >> from >> k;

            if (!buildingIDs.count(from))
            {
                cout << "Invalid building name.\n";
                continue;
            }

            if (k <= 0)
            {
                cout << "Please enter a positive number for k.\n";
                continue;
            }

            vector<int> distances =
                campus.dijkstra(buildingIDs[from]);

            vector<int> sortedDistances;
            vector<int> used(buildings.size(), 0);

            for (int i = 0; i < static_cast<int>(distances.size()); i++)
            {
                if (i != buildingIDs[from] &&
                    distances[i] != INT_MAX)
                {
                    sortedDistances.push_back(distances[i]);
                }
            }

            campus.mergeSort(sortedDistances);

            cout << "Nearest buildings to " << from << ":\n";

            int printed = 0;

            for (int distance : sortedDistances)
            {
                if (printed >= k)
                {
                    break;
                }

                for (int i = 0; i < static_cast<int>(distances.size()); i++)
                {
                    if (i != buildingIDs[from] &&
                        used[i] == 0 &&
                        distances[i] == distance)
                    {
                        cout << buildings[i]
                             << " - Distance: " << distance << "\n";

                        used[i] = 1;
                        printed++;
                        break;
                    }
                }
            }

            if (printed == 0)
            {
                cout << "No other buildings are reachable.\n";
            }
        }

        else
        {
            cout << "Unknown command. Try again.\n";
        }
    }

    return 0;
}
