#include <iostream>
#include <queue>
using namespace std;

void bfs(int **graph, int V, int start) {
    bool *visited = new bool[V];

    for (int i = 0; i < V; i++) {
        visited[i] = false;
    }

    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int i = 0; i < V; i++) {
            if (graph[node][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }

    delete[] visited;
}

int main() {
    int V;

    cout << "Enter number of vertices: ";
    cin >> V;

    // Dynamic adjacency matrix
    int **graph = new int*[V];
    for (int i = 0; i < V; i++) {
        graph[i] = new int[V];
    }

    cout << "Enter adjacency matrix:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cin >> graph[i][j];
        }
    }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    cout << "BFS Traversal: ";
    bfs(graph, V, start);

    // Free memory
    for (int i = 0; i < V; i++) {
        delete[] graph[i];
    }
    delete[] graph;

    return 0;
}