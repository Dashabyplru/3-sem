#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Вместимость рюкзака N: ";
    cin >> n;

    int m;
    cout << "Количество предметов: ";
    cin >> m;

    if (n <= 0 || m <= 0) {
        cout << "Вместимость и количество предметов должны быть больше 0.\n";
        return 0;
    }

    vector<string> name(m);
    vector<int> w(m);
    vector<int> c(m);

    for (int i = 0; i < m; i++) {
        cout << "Предмет " << i + 1 << " (название вес стоимость): ";
        cin >> name[i] >> w[i] >> c[i];
    }

    // Таблица динамического программирования размером (m + 1) x (n + 1)
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            dp[i][j] = dp[i - 1][j];

            if (w[i - 1] <= j) {
                int val = dp[i - 1][j - w[i - 1]] + c[i - 1];
                if (val > dp[i][j]) {
                    dp[i][j] = val;
                }
            }
        }
    }

    // Восстановление ответа (какие предметы взяли)
    vector<int> taken;
    int j = n;

    for (int i = m; i >= 1; i--) {
        if (dp[i][j] != dp[i - 1][j]) {
            taken.push_back(i - 1);
            j = j - w[i - 1];
        }
    }

    cout << "\nМаксимальная стоимость: " << dp[m][n] << '\n';
    cout << "Предметы в рюкзаке:\n";

    for (int i = (int)taken.size() - 1; i >= 0; i--) {
        int idx = taken[i];
        cout << name[idx] << " (вес " << w[idx] << ", стоимость " << c[idx] << ")\n";
    }

    return 0;
}
