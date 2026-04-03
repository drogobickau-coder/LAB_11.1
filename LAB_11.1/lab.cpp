#pragma execution_character_set("utf-8")
#include <windows.h>
#include <iostream>
#include <fstream>
using namespace std;

void CreateBIN(char* fname)
{
    ofstream f(fname, ios::binary);

    int n, x;
    cout << "Кількість чисел: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "x = ";
        cin >> x;
        f.write((char*)&x, sizeof(x));
    }
}

void PrintBIN(char* fname)
{
    ifstream f(fname, ios::binary);

    int x;
    cout << "\nФайл " << fname << ":\n";

    while (f.read((char*)&x, sizeof(x)))
    {
        cout << x << endl;
    }
}

void ProcessBIN(char* fname, char* gname)
{
    ifstream f(fname, ios::binary);
    ofstream g(gname, ios::binary);

    int x;
    int maxNeg = -1000000;   // найбільше від’ємне
    int minPos = 1000000;    // найменше додатне
    bool hasNeg = false, hasPos = false;

    while (f.read((char*)&x, sizeof(x)))
    {
        if (x < 0)
        {
            if (!hasNeg || x > maxNeg)
                maxNeg = x;
            hasNeg = true;
        }
        else if (x > 0)
        {
            if (!hasPos || x < minPos)
                minPos = x;
            hasPos = true;
        }
    }

    if (hasNeg)
        g.write((char*)&maxNeg, sizeof(maxNeg));

    if (hasPos)
        g.write((char*)&minPos, sizeof(minPos));
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "uk_UA.UTF-8");

    char fname[100], gname[100];

    cout << "Введіть ім'я файлу 1: ";
    cin >> fname;

    CreateBIN(fname);
    PrintBIN(fname);

    cout << "Введіть ім'я файлу 2: ";
    cin >> gname;

    ProcessBIN(fname, gname);
    PrintBIN(gname);

    return 0;
}