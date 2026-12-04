
#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    bool flag = false;
    short number = 123;

    ofstream fout("serialized.bin", ios::binary);

    if (!fout.is_open())
    {
        cout << "File error" << endl;
        return 1;
    }

    char boolType = 3;
    char boolValue = flag;

    fout.write(&boolType, 1);
    fout.write(&boolValue, 1);

    char shortType = 4;

    fout.write(&shortType, 1);
    fout.write((char*)&number, 2);

    fout.close();

    cout << "Serialization completed" << endl;
    cout << "bool = " << flag << endl;
    cout << "short = " << number << endl;

    return 0;
}
