
#include <iostream>
#include <map>
#include <functional>

#include "Graph.hpp"
#include "AdjListGraph.hpp"

// CS 372 Final Exam - Programming Question 3
// Detect cycles in a directed graph using DFS.

template <typename T>
bool hasCycle(const Graph<T>& graph)
{
    // 0 = unvisited, 1 = visiting, 2 = finished
    std::map<T, int> state;

    for (const auto& node : graph.getNodes())
        state[node] = 0;

    // Recursive DFS checks whether a path leads
    // back to a vertex still being visited.
    std::function<bool(const T&)> dfsVisit =
        [&](const T& current) -> bool
    {
        state[current] = 1;

        for (const auto& neighbor : graph.neighbors(current))
        {
            if (state[neighbor] == 1)
                return true;

            if (state[neighbor] == 0 && dfsVisit(neighbor))
                return true;
        }

        state[current] = 2;
        return false;
    };

    // Check every vertex, including disconnected parts.
    for (const auto& node : graph.getNodes())
    {
        if (state[node] == 0 && dfsVisit(node))
            return true;
    }

    return false;
}

int main()
{
    // Test 1: Graph with no cycle
    AdjListGraph<int> graph1;
    graph1.addEdge(0, 1);
    graph1.addEdge(1, 2);
    graph1.addEdge(2, 3);

    // Test 2: Graph with a cycle
    AdjListGraph<int> graph2;
    graph2.addEdge(0, 1);
    graph2.addEdge(1, 2);
    graph2.addEdge(2, 0);

    // Test 3: Graph with a self-loop
    AdjListGraph<int> graph3;
    graph3.addEdge(0, 1);
    graph3.addEdge(1, 1);

    std::cout << std::boolalpha;

    std::cout << "Graph 1 (no cycle): "
              << hasCycle(graph1) << '\n';

    std::cout << "Graph 2 (cycle): "
              << hasCycle(graph2) << '\n';

    std::cout << "Graph 3 (self-loop): "
              << hasCycle(graph3) << '\n';

    return 0;
}
