#include <iostream>
#include <vector>
#include <stack>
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

    void parallelDFS(int start) {
        vector<bool> visited(v, false);
        stack<int> st;

        st.push(start);

        cout << "\nParallel DFS Traversal: ";

        while (!st.empty()) {
            int node;

            #pragma omp critical
            {
                node = st.top();
                st.pop();
            }

            if (!visited[node]) {
                visited[node] = true;
                cout << node << " ";

                #pragma omp parallel for
                for (int i = 0; i < adj[node].size(); i++) {
                    int nbr = adj[node][i];

                    #pragma omp critical
                    {
                        if (!visited[nbr])
                            st.push(nbr);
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

    g.parallelDFS(start);

    return 0;
}