
#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    ifstream fin("serialized.bin", ios::binary);

    if (!fin.is_open())
    {
        cout << "Не удалось открыть serialized.bin" << endl;
        return 1;
    }

    char type;
    char boolValue;
    short number;

    // Читаем bool
    fin.read(&type, 1);

    if (!fin || type != 3)
    {
        cout << "Ошибка при чтении bool" << endl;
        return 1;
    }

    fin.read(&boolValue, 1);

    if (!fin || (boolValue != 0 && boolValue != 1))
    {
        cout << "Ошибка значения bool" << endl;
        return 1;
    }

    // Читаем short
    fin.read(&type, 1);

    if (!fin || type != 4)
    {
        cout << "Ошибка при чтении short" << endl;
        return 1;
    }

    fin.read((char*)&number, 2);

    if (!fin)
    {
        cout << "Ошибка при чтении числа" << endl;
        return 1;
    }

    fin.close();

    // Создаём ASM-файл
    ofstream fout("generated_data.asm");

    if (!fout.is_open())
    {
        cout << "Не удалось создать generated_data.asm" << endl;
        return 1;
    }

    fout << "restored_bool BYTE "
        << (int)boolValue << endl;

    fout << "restored_number SWORD "
        << number << endl;

    fout.close();

    cout << "Deserialization completed" << endl;
    cout << "bool = " << (boolValue != 0) << endl;
    cout << "short = " << number << endl;

    return 0;
}
