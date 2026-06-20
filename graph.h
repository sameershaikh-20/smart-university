#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <climits>
#include "stack_queue.h"
using namespace std;

// Graph - represents relationships between courses
// each course is a node (vertex)
// an edge from A to B means "A is prerequisite for B"
// we use this for:
//   1. Topological Sort - in which order to take courses
//   2. BFS - find all courses you can take after a given course
//   3. DFS - same but different traversal order
//   4. Dijkstra - shortest path (each edge weight = 1 here)
//
// Adjacency List representation:
//   - For each vertex, store list of (neighbor, weight) pairs
//   - Space: O(V + E) where V = vertices, E = edges
//   - Better than adjacency matrix for sparse graphs
class Graph {
private:
    int numVertices;
    // adjacency list: for each vertex, store (neighbor, weight)
    vector<vector<pair<int, int>>> adjList;

    // helper for DFS - marks visited nodes
    void dfsHelper(int u, vector<int>& visited) {
        visited[u] = 1;
        for (auto& edge : adjList[u]) {
            if (!visited[edge.first])
                dfsHelper(edge.first, visited);
        }
    }

    // helper for topological sort - uses recursion + stack
    void topoHelper(int u, vector<int>& visited, Stack<int>& stack) {
        visited[u] = 1;
        for (auto& edge : adjList[u]) {
            if (!visited[edge.first])
                topoHelper(edge.first, visited, stack);
        }
        // after visiting all neighbors, push to stack
        stack.push(u);
    }

public:
    Graph(int v) : numVertices(v) {
        adjList.resize(numVertices);
    }

    // add an edge from u to v with optional weight (default 1)
    void addEdge(int u, int v, int weight = 1) {
        adjList[u].push_back({v, weight});
    }

    // BFS - Breadth First Search - O(V + E) time
    // How it works:
    //   1. Start from source vertex, mark as visited
    //   2. Add all neighbors to queue
    //   3. Dequeue a vertex, visit all its unvisited neighbors
    //   4. Add those neighbors to queue
    //   5. Repeat until queue is empty
    // Like ripples in water - visits nodes level by level
    // Uses Queue (FIFO) - first discovered node is processed first
    // Useful for: finding shortest path in unweighted graph
    vector<int> bfs(int start) {
        vector<int> visited(numVertices, 0);
        Queue<int> q;
        q.enqueue(start);
        visited[start] = 1;

        while (!q.isEmpty()) {
            int u = q.dequeue();
            for (auto& edge : adjList[u]) {
                if (!visited[edge.first]) {
                    visited[edge.first] = 1;
                    q.enqueue(edge.first);
                }
            }
        }
        return visited;
    }

    // DFS - Depth First Search - O(V + E) time
    // How it works:
    //   1. Start from source vertex, mark as visited
    //   2. Go deep into first unvisited neighbor
    //   3. When stuck (no unvisited neighbors), backtrack
    //   4. Repeat until all reachable vertices are visited
    // Like exploring a maze - go as deep as possible, then backtrack
    // Uses Stack (recursion call stack) - last discovered is processed first
    // Useful for: cycle detection, topological sort, path finding
    vector<int> dfs(int start) {
        vector<int> visited(numVertices, 0);
        dfsHelper(start, visited);
        return visited;
    }

    // Dijkstra's Algorithm - O(V^2) time (O(V^2) with simple array)
    // How it works:
    //   1. Initialize distances: start=0, all others=infinity
    //   2. Pick unvisited vertex with minimum distance
    //   3. Mark it as done, update distances to its neighbors
    //   4. Repeat until all vertices are done
    // Finds shortest path from start to ALL other vertices
    // Since all edges have weight 1 here, it's similar to BFS
    // But this works for weighted graphs too (unlike BFS)
    vector<int> dijkstra(int start) {
        vector<int> dist(numVertices, INT_MAX);
        vector<bool> done(numVertices, false);
        dist[start] = 0;

        for (int i = 0; i < numVertices - 1; i++) {
            // find unvisited node with minimum distance
            int u = -1;
            for (int j = 0; j < numVertices; j++) {
                if (!done[j] && (u == -1 || dist[j] < dist[u]))
                    u = j;
            }

            if (u == -1 || dist[u] == INT_MAX)
                break;

            done[u] = true;

            // update distances to neighbors
            for (auto& edge : adjList[u]) {
                if (!done[edge.first] && dist[u] + edge.second < dist[edge.first])
                    dist[edge.first] = dist[u] + edge.second;
            }
        }
        return dist;
    }

    // Topological Sort - O(V + E) time
    // How it works:
    //   1. Do DFS from each unvisited vertex
    //   2. After visiting all neighbors of a vertex, push it to stack
    //   3. Pop all from stack - that's the topological order
    // Result: prerequisites come before their dependents
    // Only works on DAG (Directed Acyclic Graph)
    // Useful for: task scheduling, course prerequisites, build systems
    vector<int> topologicalSort() {
        vector<int> visited(numVertices, 0);
        Stack<int> stack;

        for (int i = 0; i < numVertices; i++) {
            if (!visited[i])
                topoHelper(i, visited, stack);
        }

        vector<int> result;
        while (!stack.isEmpty())
            result.push_back(stack.pop());

        return result;
    }
};

#endif
