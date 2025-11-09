#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define V 10   
#define E 20   
#define INF 999999

int graph[V][V];


int minDistance(int dist[], int visited[]) {
    int min = INF, min_index = -1;
    for (int v = 0; v < V; v++)
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    return min_index;
}


void dijkstra(int src, int dist_out[]) {
    int dist[V];
    int visited[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited);
        visited[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }

    for (int i = 0; i < V; i++)
        dist_out[i] = dist[i];
}


void generateRandomGraph() {
    srand(time(NULL));

    
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            graph[i][j] = 0;

    int edges = 0;
    while (edges < E) {
        int a = rand() % V;
        int b = rand() % V;
        int w = rand() % 20 + 1;  

        if (a != b && graph[a][b] == 0) {
            graph[a][b] = w;
            graph[b][a] = w;
            edges++;
        }
    }
}


void printGraph() {
    printf("=== 무작위 그래프 (인접 행렬) ===\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++)
            if (graph[i][j] == 0)
                printf("%3s", "-");
            else
                printf("%3d", graph[i][j]);
        printf("\n");
    }
    printf("\n");
}

void printAllShortestPaths() {
    printf("=== 모든 노드 쌍 최단 거리 (총 45쌍) ===\n");
    int dist[V];
    for (int i = 0; i < V; i++) {
        dijkstra(i, dist);
        for (int j = i + 1; j < V; j++) {
            printf("%d -> %d : ", i, j);
            if (dist[j] == INF)
                printf("연결 안됨\n");
            else
                printf("%d\n", dist[j]);
        }
    }
}

int main() {
    generateRandomGraph();
    printGraph();
    printAllShortestPaths();
    return 0;
}
