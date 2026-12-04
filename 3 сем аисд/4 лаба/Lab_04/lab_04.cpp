#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");
    int n = 6;

    const int INF = 10000;

    int D[6][6] = {
        {0, 28, 21, 59, 12, 27},
        {7,  0, 24, INF, 21, 9},
        {9, 32, 0, 13, 11, INF},
        {8, INF, 5, 0, 16, INF},
        {14, 13, 15, 10, 0, 22},
        {15, 18, INF, INF, 6, 0}
    };

    int S[6][6];
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            if (i == j) {
                S[i][j] = 0; 
            }
            else if (D[i][j] != INF) {
                S[i][j] = j + 1;
            }
            else {
                S[i][j] = 0;
            }
        }
    }

    for (int k = 0; k < 6; k++) {
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 6; j++) {
                if (D[i][k] != INF && D[k][j] != INF) {
                    if (D[i][j] > D[i][k] + D[k][j]) {
                        D[i][j] = D[i][k] + D[k][j];
                        S[i][j] = S[i][k];
                    }
                }
            }
        }
    }

    // Вывод результатов на экран
    cout << "Матрица D" << endl;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            cout << setw(4) << D[i][j];
        }
        cout << endl;
    }

    cout << "\nМатрица S" << endl;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            cout << setw(4) << S[i][j];
        }
        cout << endl;
    }

    return 0;
}