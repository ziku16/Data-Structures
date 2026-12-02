#include <iostream>
#include <vector>

using namespace std;

// Recursive DFS function
void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited) {
    // Mark the current node as visited and process it
    visited[node] = true;
    cout << node << " ";

    // Recur for all unvisited adjacent vertices
    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited);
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

    vector<bool> visited(vertices, false);

    cout << "DFS traversal starting from vertex 0: ";
    dfs(0, adj, visited);
    cout << endl;

    return 0;
}