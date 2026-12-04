#include <iostream>
#include <queue>

using namespace std;

const int V = 9;
const int INF = 1e9; 

struct Edge {
    int to;
    int weight;
};

struct Node {
    Edge edge;
    Node* next;
};

void addEdge(Node* adj[], int u, int v, int w) {
    Node* newNode = new Node{ {v, w}, adj[u] };
    adj[u] = newNode;
    newNode = new Node{ {u, w}, adj[v] };
    adj[v] = newNode;
}

int main() {
    setlocale(LC_ALL, "RU");
    Node* adj[V];
    for (int i = 0; i < V; i++) adj[i] = nullptr;

    // A=0, B=1, C=2, D=3, E=4, F=5, G=6, H=7, I=8
    addEdge(adj, 0, 1, 7);   
    addEdge(adj, 0, 2, 10);  
    addEdge(adj, 1, 5, 9);   
    addEdge(adj, 1, 6, 27);  
    addEdge(adj, 2, 5, 8);   
    addEdge(adj, 2, 4, 31);  
    addEdge(adj, 5, 7, 11);  
    addEdge(adj, 6, 8, 15);  
    addEdge(adj, 7, 3, 17);  
    addEdge(adj, 7, 8, 15);  
    addEdge(adj, 4, 3, 32);  
    addEdge(adj, 3, 8, 21);  

    char startChar;
    cout << "Введите стартовую вершину (A-I): ";
    cin >> startChar;

    if (startChar >= 'a' && startChar <= 'i') {
        startChar = startChar - 'a' + 'A';
    }

    int start = startChar - 'A';
    if (start < 0 || start >= V) {
        cout << "Ошибка: неверная вершина!" << endl;
        return 1;
    }

    int dist[V];
    bool visited[V];
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = false;
    }
    dist[start] = 0;
    //1 - расстояние; 2 - индекс
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({ 0, start });

    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();

        if (visited[u]) continue;
        visited[u] = true;

        Node* curr = adj[u];
        while (curr != nullptr) {
            int v = curr->edge.to;
            int weight = curr->edge.weight;

            if (!visited[v] && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({ dist[v], v });
            }
            curr = curr->next;
        }
    }

    cout << "\nКратчайшие расстояния от вершины " << startChar << ":" << endl;
    for (int i = 0; i < V; i++) {
        char vertexChar = 'A' + i;
        cout << "До " << vertexChar << ": ";
        if (dist[i] == INF) {
            cout << "недостижимо" << endl;
        }
        else {
            cout << dist[i] << endl;
        }
    }

    for (int i = 0; i < V; i++) {
        Node* curr = adj[i];
        while (curr != nullptr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    return 0;
}