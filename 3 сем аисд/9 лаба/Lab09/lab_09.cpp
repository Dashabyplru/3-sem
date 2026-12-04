#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int CITIES = 8;
const int MAX_POP = 100;

int graph[CITIES][CITIES] = {
    {0, 10, 15, 20, 25, 30, 35, 40},
    {10, 0, 35, 25, 30, 20, 15, 10},
    {15, 35, 0, 30, 20, 25, 10, 15},
    {20, 25, 30, 0, 15, 10, 20, 25},
    {25, 30, 20, 15, 0, 35, 25, 30},
    {30, 20, 25, 10, 35, 0, 30, 20},
    {35, 15, 10, 20, 25, 30, 0, 35},
    {40, 10, 15, 25, 30, 20, 35, 0}
};

int pop[MAX_POP][CITIES];
int fit[MAX_POP];

int routeLength(int route[]) {
    int len = 0;
    for (int i = 0; i < CITIES - 1; i++) {
        len = len + graph[route[i]][route[i + 1]];
    }
    len = len + graph[route[CITIES - 1]][route[0]];
    return len;
}

void randomRoute(int route[]) {
    for (int i = 0; i < CITIES; i++) {
        route[i] = i;
    }
    for (int i = 0; i < CITIES; i++) {
        int j = rand() % CITIES;
        int tmp = route[i];
        route[i] = route[j];
        route[j] = tmp;
    }
}

void copyRoute(int dest[], int src[]) {
    for (int i = 0; i < CITIES; i++) {
        dest[i] = src[i];
    }
}

void crossover(int p1[], int p2[], int child[]) {
    int start = rand() % CITIES;
    int end = rand() % CITIES;
    if (start > end) {
        int tmp = start;
        start = end;
        end = tmp;
    }

    for (int i = 0; i < CITIES; i++) {
        child[i] = -1;
    }

    for (int i = start; i <= end; i++) {
        child[i] = p1[i];
    }

    int pos = (end + 1) % CITIES;
    for (int i = 0; i < CITIES; i++) {
        int city = p2[(start + i) % CITIES];
        int used = 0;
        for (int x = 0; x < CITIES; x++) {
            if (child[x] == city) {
                used = 1;
            }
        }
        if (used == 0) {
            child[pos] = city;
            pos = (pos + 1) % CITIES;
        }
    }
}

void mutate(int route[], int percent) {
    if (rand() % 100 < percent) {
        int a = rand() % CITIES;
        int b = rand() % CITIES;
        int tmp = route[a];
        route[a] = route[b];
        route[b] = tmp;
    }
}

int findBest() {
    int best = 0;
    for (int i = 1; i < MAX_POP; i++) {
        if (fit[i] < fit[best]) {
            best = i;
        }
    }
    return best;
}

int findWorst() {
    int worst = 0;
    for (int i = 1; i < MAX_POP; i++) {
        if (fit[i] > fit[worst]) {
            worst = i;
        }
    }
    return worst;
}

int main() {
    setlocale(LC_ALL, "rus");
    srand(time(0));

    int popSize, offspring, evolutions, mutPercent;

    cout << "Размер популяции: ";
    cin >> popSize;
    cout << "Количество потомков: ";
    cin >> offspring;
    cout << "Количество эволюций: ";
    cin >> evolutions;
    cout << "Процент мутаций: ";
    cin >> mutPercent;

    for (int i = 0; i < popSize; i++) {
        randomRoute(pop[i]);
        fit[i] = routeLength(pop[i]);
    }

    for (int e = 1; e <= evolutions; e++) {
        int best = findBest();

        cout << "Эволюция " << e << ": маршрут ";
        for (int i = 0; i < CITIES; i++) {
            cout << pop[best][i] + 1;
            if (i + 1 < CITIES) {
                cout << " -> ";
            }
        }
        cout << ", длина: " << fit[best] << '\n';

        for (int k = 0; k < offspring; k++) {
            int p1 = rand() % popSize;
            int p2 = rand() % popSize;

            int child[CITIES];
            crossover(pop[p1], pop[p2], child);
            mutate(child, mutPercent);

            int len = routeLength(child);
            int worst = findWorst();

            if (len < fit[worst]) {
                copyRoute(pop[worst], child);
                fit[worst] = len;
            }
        }
    }

    int best = findBest();

    cout << "\nИтоговый маршрут: ";
    for (int i = 0; i < CITIES; i++) {
        cout << pop[best][i] + 1;
        if (i + 1 < CITIES) {
            cout << " -> ";
        }
    }
    cout << ", длина: " << fit[best] << '\n';

    return 0;
}
