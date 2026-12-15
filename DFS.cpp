#include <iostream>
#include <vector>
#include <stack>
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

    // Recursive DFS
    void DFSUtil(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                DFSUtil(v, visited);
            }
        }
    }

    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "DFS Traversal (Recursive): ";
        DFSUtil(start, visited);
        cout << endl;
    }

    // Iterative DFS
    void DFS_Iterative(int start) {
        vector<bool> visited(V, false);
        stack<int> st;

        st.push(start);

        cout << "DFS Traversal (Iterative): ";
        while (!st.empty()) {
            int u = st.top();
            st.pop();

            if (visited[u]) continue;
            visited[u] = true;
            cout << u << " ";

            // Push in reverse so the first neighbour is visited first
            for (auto it = adj[u].rbegin(); it != adj[u].rend(); ++it) {
                if (!visited[*it]) {
                    st.push(*it);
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
    g.DFS(0);
    g.DFS_Iterative(0);

    // Graph 2: contains cycles
    Graph h(4);     // vertices 0 to 3
    h.addEdge(0, 1);
    h.addEdge(0, 2);
    h.addEdge(1, 2);
    h.addEdge(2, 3);
    h.addEdge(1, 3);

    cout << "\nGraph 2 (with cycles)" << endl;
    h.DFS(0);
    h.DFS_Iterative(0);

    return 0;
}