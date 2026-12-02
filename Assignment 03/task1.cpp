
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int V = 8;

vector<pair<int, int>> adj[V];

// 1. Depth First Search (DFS)
void DFS(int node, bool visited[]) {
    visited[node] = true;

    cout << char(node + 'A') << " ";

    for (auto edge : adj[node]) {
        int next = edge.first;

        if (!visited[next]) {
            DFS(next, visited);
        }
    }
}

// 2. Breadth First Search (BFS)
void BFS(int start) {
    bool visited[V] = {false};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << char(node + 'A') << " ";

        for (auto edge : adj[node]) {
            int next = edge.first;

            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }
}

// 3. Dijkstra's Algorithm
void Dijkstra(int start) {
    vector<int> dist(V, INT_MAX);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (d > dist[node])
            continue;

        for (auto edge : adj[node]) {
            int next = edge.first;
            int weight = edge.second;

            if (dist[node] + weight < dist[next]) {
                dist[next] = dist[node] + weight;
                pq.push({dist[next], next});
            }
        }
    }

    cout << "\nShortest Distances from A:\n";

    for (int i = 0; i < V; i++) {
        cout << char(i + 'A') << " = ";

        if (dist[i] == INT_MAX)
            cout << "INF";
        else
            cout << dist[i];

        cout << endl;
    }
}

// 4. Kahn's Algorithm
void KahnsAlgorithm(int n, vector<vector<int>>& graph) {

    vector<int> indegree(n, 0);

    // Calculate indegree
    for (int i = 0; i < n; i++) {
        for (int node : graph[i]) {
            indegree[node]++;
        }
    }

    queue<int> q;

    // Insert vertices with zero indegree
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) {
            q.push(i);
        }
    }

    int count = 0;

    cout << "\nTopological Order: ";

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << char(node + 'A') << " ";
        count++;

        for (int next : graph[node]) {
            indegree[next]--;

            if (indegree[next] == 0) {
                q.push(next);
            }
        }
    }

    if (count != n) {
        cout << "\nCycle detected!";
    }

    cout << endl;
}

int main() {

    // Adding weighted connections

    auto addEdge = [](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };

    addEdge(0, 1, 1);   // A-B
    addEdge(0, 2, 2);   // A-C
    addEdge(0, 3, 3);   // A-D
    addEdge(1, 3, 5);   // B-D
    addEdge(1, 7, 12);  // B-H
    addEdge(2, 3, 2);   // C-D
    addEdge(2, 4, 4);   // C-E
    addEdge(3, 4, 1);   // D-E
    addEdge(3, 5, 1);   // D-F
    addEdge(4, 6, 6);   // E-G
    addEdge(6, 7, 2);   // G-H

    // DFS
    bool visited[V] = {false};

    cout << "DFS Traversal: ";
    DFS(0, visited);

    // BFS
    cout << "\n\nBFS Traversal: ";
    BFS(0);

    // Dijkstra
    Dijkstra(0);

    // Kahn's Algorithm
    // Separate directed acyclic example

    vector<vector<int>> directedGraph(6);

    directedGraph[5].push_back(2);
    directedGraph[5].push_back(0);
    directedGraph[4].push_back(0);
    directedGraph[4].push_back(1);
    directedGraph[2].push_back(3);
    directedGraph[3].push_back(1);

    KahnsAlgorithm(6, directedGraph);

    return 0;
}
