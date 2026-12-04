
#include <iostream>
#include <string>

using namespace std;

struct Node {
    char symbol;
    int frequency;
    Node* left;
    Node* right;
    bool used;

    Node(char s, int f) {
        symbol = s;
        frequency = f;
        left = NULL;
        right = NULL;
        used = false;
    }
};

// Подсчет частоты символов
void countFrequency(string text, int freq[]) {
    for (int i = 0; i < text.length(); i++) {
        freq[(unsigned char)text[i]]++;
    }
}

// Поиск двух узлов с наименьшей частотой
Node* buildTree(Node* nodes[], int count) {
    while (true) {
        int first = -1;
        int second = -1;

        for (int i = 0; i < count; i++) {
            if (!nodes[i]->used) {
                if (first == -1 ||
                    nodes[i]->frequency < nodes[first]->frequency) {
                    second = first;
                    first = i;
                }
                else if (second == -1 ||
                    nodes[i]->frequency < nodes[second]->frequency) {
                    second = i;
                }
            }
        }

        if (second == -1) {
            return nodes[first];
        }

        Node* parent = new Node('\0',
            nodes[first]->frequency + nodes[second]->frequency);

        parent->left = nodes[first];
        parent->right = nodes[second];

        nodes[first]->used = true;
        nodes[second]->used = true;

        nodes[count] = parent;
        count++;
    }
}

// Формирование кодов символов
void buildCodes(Node* root, string code, string codes[]) {
    if (root == NULL) {
        return;
    }

    if (root->left == NULL && root->right == NULL) {
        if (code == "") {
            code = "0";
        }

        codes[(unsigned char)root->symbol] = code;
        return;
    }

    buildCodes(root->left, code + "0", codes);
    buildCodes(root->right, code + "1", codes);
}

int main() {
    string text;

    cout << "Algoritm Huffmana" << endl;
    cout << "Vvedite tekst: ";
    getline(cin, text);

    if (text.length() == 0) {
        cout << "Tekst pustoi!" << endl;
        return 0;
    }

    int freq[256] = { 0 };
    string codes[256];

    // Подсчет частоты
    countFrequency(text, freq);

    // Создание начальных узлов
    Node* nodes[512];
    int count = 0;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            nodes[count] = new Node((char)i, freq[i]);
            count++;
        }
    }

    // Построение дерева
    Node* root = buildTree(nodes, count);

    // Получение кодов
    buildCodes(root, "", codes);

    // Вывод таблицы частот
    cout << "\nTablica chastot:" << endl;
    cout << "------------------------" << endl;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            cout << (char)i << "\t"
                << freq[i] << "\t"
                << (double)freq[i] / text.length() * 100
                << "%" << endl;
        }
    }

    // Вывод кодов
    cout << "\nKody Huffmana:" << endl;
    cout << "------------------------" << endl;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            cout << (char)i << "\t"
                << codes[i] << endl;
        }
    }

    // Кодирование текста
    string result = "";

    for (int i = 0; i < text.length(); i++) {
        result += codes[(unsigned char)text[i]];
    }

    cout << "\nZakodirovannaya posledovatelnost:" << endl;
    cout << result << endl;

    cout << "\nDlina ishodnogo teksta: "
        << text.length() << " bait" << endl;

    cout << "Dlina zakodirovannogo teksta: "
        << result.length() << " bit" << endl;

    return 0;
}
