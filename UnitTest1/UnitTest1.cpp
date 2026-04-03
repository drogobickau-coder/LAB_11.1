#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../LAB_11.1/lab.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

extern void ProcessBIN(char* fname, char* gname);

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(Test_ProcessBIN)
        {
            char fname[] = "test.dat";
            char gname[] = "result.dat";

            ofstream f(fname, ios::binary);
            int data[] = { -5, -2, 3, 10, -1, 7 };
            for (int i = 0; i < 6; i++)
                f.write((char*)&data[i], sizeof(int));
            f.close();

            ProcessBIN(fname, gname);

            ifstream g(gname, ios::binary);

            int a, b;
            g.read((char*)&a, sizeof(int));
            g.read((char*)&b, sizeof(int));

            Assert::AreEqual(-1, a);
            Assert::AreEqual(3, b);
        }
    };
}