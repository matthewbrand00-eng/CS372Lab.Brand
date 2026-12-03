
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

#include "Graph.hpp"
#include "AdjListGraph.hpp"

// CS 372 Final Exam - Programming Question 2
// Finds the shortest path using the BFS function
// from the professor's Graph class.

template <typename T>
std::vector<int> shortestPath(
    const Graph<T>& aGraph,
    int start,
    int destination)
{
    if (!aGraph.hasNode(start) || !aGraph.hasNode(destination))
        throw std::out_of_range("Invalid vertex");

    if (start == destination)
        return {start};

    // BFS keeps track of each vertex's parent.
    auto parents = aGraph.bfs(start);

    if (parents.find(destination) == parents.end())
        return {};

    std::vector<int> path;
    int current = destination;

    // Work backward from the destination.
    while (current != start)
    {
        path.push_back(current);
        current = parents.at(current);
    }

    path.push_back(start);

    // Put the path in the correct order.
    std::reverse(path.begin(), path.end());

    return path;
}

void printPath(const std::vector<int>& path)
{
    if (path.empty())
    {
        std::cout << "No path found";
        return;
    }

    for (std::size_t i = 0; i < path.size(); i++)
    {
        std::cout << path[i];

        if (i + 1 < path.size())
            std::cout << " -> ";
    }
}

int main()
{
    AdjListGraph<int> graph;

    // Add vertices 0 through 6.
    // Vertex 6 will have no connections.
    for (int i = 0; i <= 6; i++)
        graph.addNode(i);

    // Build the graph.
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 4);
    graph.addEdge(3, 5);
    graph.addEdge(4, 5);
    graph.addEdge(1, 5);

    // Test 1: Normal shortest path.
    std::cout << "Shortest path from 0 to 5: ";
    printPath(shortestPath(graph, 0, 5));
    std::cout << '\n';

    // Test 2: Same starting and ending vertex.
    std::cout << "Shortest path from 2 to 2: ";
    printPath(shortestPath(graph, 2, 2));
    std::cout << '\n';

    // Test 3: Destination cannot be reached.
    std::cout << "Shortest path from 0 to 6: ";
    printPath(shortestPath(graph, 0, 6));
    std::cout << '\n';

    // Test 4: Invalid vertex.
    try
    {
        shortestPath(graph, 0, 99);
    }
    catch (const std::out_of_range& error)
    {
        std::cout << "Invalid vertex test: "
                  << error.what() << '\n';
    }

    return 0;
}

