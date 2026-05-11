#include <iostream>
using namespace std;

void DFS(int **graph, int vertices, int node, bool visited[]) {
    visited[node] = true;

    cout << node << " ";

    for (int i = 0; i < vertices; i++) {
        if (graph[node][i] == 1 && !visited[i]) {
            DFS(graph, vertices, i, visited);
        }
    }
}

int main() {
    int vertices;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    int **graph = new int*[vertices];

    for (int i = 0; i < vertices; i++) {
        graph[i] = new int[vertices];
    }

    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            cin >> graph[i][j];
        }
    }

    bool *visited = new bool[vertices];

    for (int i = 0; i < vertices; i++) {
        visited[i] = false;
    }

    cout << "DFS Traversal: ";

    // Run DFS for every unvisited node
    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            DFS(graph, vertices, i, visited);
        }
    }

    // Free memory
    for (int i = 0; i < vertices; i++) {
        delete[] graph[i];
    }

    delete[] graph;
    delete[] visited;

    return 0;
}