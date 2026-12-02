#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Iterative BFS function
void bfs(int startNode, const vector<vector<int>>& adj, int vertices) {
    vector<bool> visited(vertices, false);
    queue<int> q;

    // Mark the start node as visited and enqueue it
    visited[startNode] = true;
    q.push(startNode);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << current << " ";

        // Enqueue all unvisited adjacent vertices
        for (int neighbor : adj[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

int main() {
    int vertices = 5;
    vector<vector<int>> adj(vertices);

    // Build an undirected graph
    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);

    cout << "BFS traversal starting from vertex 0: ";
    bfs(0, adj, vertices);
    cout << endl;

    return 0;
}