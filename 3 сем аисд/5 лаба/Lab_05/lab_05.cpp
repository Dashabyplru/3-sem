
#include <iostream>
using namespace std;

const int N = 8;
const int INF = 9999;

// Матрица весов графа
int graph[N][N] = {
    {0,   2, INF, 8,   2, INF, INF, INF},
    {2,   0, 3,   10,  5, INF, INF, INF},
    {INF, 3, 0,   INF, 12, INF, INF, 7},
    {8,   10, INF, 0, 14, 3,   1,   INF},
    {2,   5, 12,  14,  0, 11,  4,   8},
    {INF, INF, INF, 3, 11, 0,   6,   INF},
    {INF, INF, INF, 1, 4,  6,   0,   9},
    {INF, INF, 7,   INF, 8, INF, 9,   0}
};

// Алгоритм Прима
void primMST() {
    int parent[N];
    int key[N];
    bool inTree[N] = {};

    for (int i = 0; i < N; i++) {
        key[i] = INF;
        parent[i] = -1;
    }

    key[0] = 0;

    for (int count = 0; count < N; count++) {
        int u = -1;
        int minWeight = INF;

        for (int v = 0; v < N; v++) {
            if (!inTree[v] && key[v] < minWeight) {
                minWeight = key[v];
                u = v;
            }
        }

        if (u == -1) {
            cout << "Граф несвязный. Остовное дерево построить нельзя.\n\n";
            return;
        }

        inTree[u] = true;

        for (int v = 0; v < N; v++) {
            if (graph[u][v] != INF &&
                !inTree[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    int totalWeight = 0;

    cout << "Алгоритм Прима\n";
    cout << "Ребро\tВес ребра\n";

    for (int i = 1; i < N; i++) {
        cout << parent[i] + 1 << " - " << i + 1
            << "\t" << graph[i][parent[i]] << '\n';

        totalWeight += graph[i][parent[i]];
    }

    cout << "Общий вес дерева: " << totalWeight << "\n\n";
}

struct Edge {
    int from;
    int to;
    int weight;
};

int dsuParent[N];

int findRoot(int v) {
    while (dsuParent[v] != v) {
        v = dsuParent[v];
    }
    return v;
}

void unionSets(int a, int b) {
    int rootA = findRoot(a);
    int rootB = findRoot(b);

    if (rootA != rootB) {
        dsuParent[rootA] = rootB;
    }
}

void bubbleSort(Edge edges[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

// Алгоритм Краскала
void kruskalMST() {
    Edge edges[N * (N - 1) / 2];
    int edgeCount = 0;

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (graph[i][j] != INF) {
                edges[edgeCount].from = i;
                edges[edgeCount].to = j;
                edges[edgeCount].weight = graph[i][j];
                edgeCount++;
            }
        }
    }

    bubbleSort(edges, edgeCount);

    for (int i = 0; i < N; i++) {
        dsuParent[i] = i;
    }

    Edge mst[N - 1];
    int mstCount = 0;
    int totalWeight = 0;

    for (int i = 0; i < edgeCount; i++) {
        int rootA = findRoot(edges[i].from);
        int rootB = findRoot(edges[i].to);

        if (rootA != rootB) {
            mst[mstCount] = edges[i];
            mstCount++;

            totalWeight += edges[i].weight;

            unionSets(rootA, rootB);

            if (mstCount == N - 1) {
                break;
            }
        }
    }

    cout << "Алгоритм Краскала\n";

    if (mstCount != N - 1) {
        cout << "Граф несвязный. Остовное дерево построить нельзя.\n";
        return;
    }

    cout << "Ребро\tВес ребра\n";

    for (int i = 0; i < mstCount; i++) {
        cout << mst[i].from + 1 << " - "
            << mst[i].to + 1 << "\t"
            << mst[i].weight << '\n';
    }

    cout << "Общий вес дерева: " << totalWeight << "\n";
}

int main() {
    setlocale(LC_ALL, "RU");
    primMST();
    kruskalMST();

    return 0;
}
