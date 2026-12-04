#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;

const int N = 10;


struct Edge { int u, v; };
vector<Edge> edgeList = {
    {1,2},
    {1,5},
    {2,7},
    {2,8},
    {3,8},
    {4,6},
    {4,9},
    {5,6},
    {6,9},
    {7,8},
    {9,10}
};


int adjMatrix[N + 1][N + 1];


vector<vector<int>> adjList(N + 1);


void buildMatrix() {
    for (int i = 0; i <= N; i++)
        for (int j = 0; j <= N; j++)
            adjMatrix[i][j] = 0;
    for (auto& e : edgeList) {
        adjMatrix[e.u][e.v] = 1;
        adjMatrix[e.v][e.u] = 1;
    }
}


void buildList() {
    for (auto& e : edgeList) {
        adjList[e.u].push_back(e.v);
        adjList[e.v].push_back(e.u);
    }
}


void printEdgeList() {
    cout << "\n 1. Список рёбер (Edge List) \n";
    for (auto& e : edgeList)
        cout << "(" << e.u << ", " << e.v << ")  ";
    cout << "\nВсего рёбер: " << edgeList.size() << "\n";
}

void printMatrix() {
    cout << "\n 2. Матрица смежности (Adjacency Matrix) \n    ";
    for (int j = 1; j <= N; j++) cout << setw(3) << j;
    cout << "\n";
    for (int i = 1; i <= N; i++) {
        cout << setw(3) << i << " ";
        for (int j = 1; j <= N; j++)
            cout << setw(3) << adjMatrix[i][j];
        cout << "\n";
    }
}

void printList() {
    cout << "\n 3. Список смежности (Adjacency List) \n";
    for (int v = 1; v <= N; v++) {
        cout << v << ": ";
        for (int u : adjList[v]) cout << u << " ";
        cout << "\n";
    }
}


void BFS(int start) {
    vector<bool> visited(N + 1, false);
    queue<int> q;
    q.push(start);
    visited[start] = true;

    vector<int> order;
    while (!q.empty()) {
        int v = q.front(); q.pop();
        order.push_back(v);
        for (int u : adjList[v]) {
            if (!visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }

    cout << "\n BFS (поиск в ширину) от вершины " << start << " \n";
    for (int v : order) cout << v << " ";
    cout << "\n";
}


void DFS(int start) {
    vector<bool> visited(N + 1, false);
    stack<int> s;
    s.push(start);

    vector<int> order;
    while (!s.empty()) {
        int v = s.top(); s.pop();
        if (visited[v]) continue;
        visited[v] = true;
        order.push_back(v);

        for (auto it = adjList[v].rbegin(); it != adjList[v].rend(); ++it)
            if (!visited[*it]) s.push(*it);
    }

    cout << "\nDFS (поиск в глубину) от вершины " << start << "\n";
    for (int v : order) cout << v << " ";
    cout << "\n";
}


int main() {
    setlocale(LC_ALL, "Russian");


    buildMatrix();
    buildList();

    printEdgeList();
    printMatrix();
    printList();

    BFS(1);
    DFS(1);

    return 0;
}