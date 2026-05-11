#include <iostream>
#include <climits>
using namespace std;

int minDistance(int dist[], bool visited[], int V) {
    int minVal = INT_MAX;
    int minIndex = -1;

    for (int i = 0; i < V; i++) {
        if (!visited[i] && dist[i] < minVal) {
            minVal = dist[i];
            minIndex = i;
        }
    }

    return minIndex;
}

// Recursive function to print path
void printPath(int parent[], int j) {

    if (parent[j] == -1) {
        cout << j;
        return;
    }

    printPath(parent, parent[j]);
    cout << " -> " << j;
}

void dijkstra(int graph[100][100], int V, int s) {

    int dist[100];
    bool visited[100];
    int parent[100];

    // Initialize
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[s] = 0;

    for (int count = 0; count < V - 1; count++) {

        int u = minDistance(dist, visited, V);

        visited[u] = true;

        for (int v = 0; v < V; v++) {

            if (!visited[v] &&
                graph[u][v] &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];

                // Store parent
                parent[v] = u;
            }
        }
    }

    // Output
    cout << "\nVertex\tDistance\tPath\n";

    for (int i = 0; i < V; i++) {

        cout << i << "\t" << dist[i] << "\t\t";

        printPath(parent, i);

        cout << endl;
    }
}

int main() {

    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    int graph[100][100] = {0};

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v weight):\n";

    for (int i = 0; i < E; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        graph[u][v] = w;
        graph[v][u] = w; // Remove for directed graph
    }

    int source;

    cout << "Enter source vertex: ";
    cin >> source;

    dijkstra(graph, V, source);

    return 0;
}