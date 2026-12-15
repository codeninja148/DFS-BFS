#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

public:
    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);   // Undirected graph
    }

    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS Traversal: ";
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }
};

int main() {
    // Graph 1: tree
    Graph g(6);     // vertices 0 to 5
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    cout << "Graph 1 (tree)" << endl;
    g.BFS(0);

    // Graph 2: contains cycles
    Graph h(4);     // vertices 0 to 3
    h.addEdge(0, 1);
    h.addEdge(0, 2);
    h.addEdge(1, 2);
    h.addEdge(2, 3);
    h.addEdge(1, 3);

    cout << "\nGraph 2 (with cycles)" << endl;
    h.BFS(0);

    return 0;
}