#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>
using namespace std;

class Graph {
    int v;
    vector<vector<int>> adj;

public:
    Graph(int n) : v(n), adj(n) {}

    void addEdge(int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void parallelBFS(int start) {
        vector<bool> visited(v, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nParallel BFS Traversal: ";

        while (!q.empty()) {
            int sz = q.size();
            vector<int> level;

            while (sz--) {
                int node = q.front();
                q.pop();

                level.push_back(node);
                cout << node << " ";
            }

            #pragma omp parallel for
            for (int i = 0; i < level.size(); i++) {
                for (int nbr : adj[level[i]]) {

                    #pragma omp critical
                    {
                        if (!visited[nbr]) {
                            visited[nbr] = true;
                            q.push(nbr);
                        }
                    }
                }
            }
        }
        cout << endl;
    }
};

int main() {
    int v, e, a, b, start;

    cout << "Enter number of vertices: ";
    cin >> v;

    Graph g(v);

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges:\n";
    for (int i = 0; i < e; i++) {
        cin >> a >> b;
        g.addEdge(a, b);
    }

    cout << "Enter starting vertex: ";
    cin >> start;

    g.parallelBFS(start);

    return 0;
}