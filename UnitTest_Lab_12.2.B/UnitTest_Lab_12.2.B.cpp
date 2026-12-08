#include "pch.h"
#include "CppUnitTest.h"

#include "../Lab_12_2_B/Lab_12_2_B.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
    TEST_CLASS(UnitTest)
    {
    public:

        TEST_METHOD(TestPercentExcellent)
        {
            char fname[] = "test.dat";

            ofstream fout(fname, ios::binary);

            Student s;

            s.spec = KN;
            s.fiz = 5;
            s.mat = 5;
            s.prog = 5;

            fout.write((char*)&s, sizeof(Student));

            s.spec = INF;
            s.fiz = 4;
            s.mat = 5;
            s.chys = 5;

            fout.write((char*)&s, sizeof(Student));

            fout.close();

            double result = PercentExcellent(fname);

            Assert::AreEqual(50.0, result);
        }
    };
}