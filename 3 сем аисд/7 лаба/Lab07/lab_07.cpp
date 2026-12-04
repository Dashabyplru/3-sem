#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    int n;
    cout << "Введите количество элементов последовательности N: ";
    cin >> n;

    if (n <= 0) {
        cout << "Количество элементов должно быть положительным.\n";
        return 0;
    }

    vector<int> a(n);
    cout << "Введите элементы последовательности: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // dp[i] — длина наибольшей возрастающей подпоследовательности,
    // оканчивающейся на элементе с индексом i
    vector<int> dp(n, 1);
    // prev[i] — индекс предыдущего элемента в подпоследовательности,
    // оканчивающейся на i (-1, если i — первый)
    vector<int> prev(n, -1);

    int maxLen = 1;
    int lastIndex = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (a[j] < a[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
                prev[i] = j;
            }
        }
        if (dp[i] > maxLen) {
            maxLen = dp[i];
            lastIndex = i;
        }
    }

    // Воссоздаём саму подпоследовательность, идём назад по prev
    vector<int> lis;
    for (int i = lastIndex; i != -1; i = prev[i]) {
        lis.push_back(a[i]);
    }
    reverse(lis.begin(), lis.end());

    cout << "Длина максимальной возрастающей подпоследовательности: " << maxLen << '\n';
    cout << "Максимальная возрастающая подпоследовательность: ";
    for (int i = 0; i < (int)lis.size(); i++) {
        cout << lis[i];
        if (i + 1 < (int)lis.size()) {
            cout << ", ";
        }
    }
    cout << '\n';

    return 0;
}
