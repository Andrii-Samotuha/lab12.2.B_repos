// Lab_12_2_B.cpp

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Spec { ME, FI, TN, INF, KN };

struct Student
{
    char prizv[30];
    unsigned kurs;
    Spec spec;
    int fiz;
    int mat;

    union
    {
        int prog;
        int chys;
        int ped;
    };
};

void CreateBIN(char* fname, const int N)
{
    ofstream fout(fname, ios::binary);

    Student s;
    int spec;

    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.get();
        cin.sync();

        cout << "Прізвище: ";
        cin.getline(s.prizv, sizeof(s.prizv));

        cout << "Курс: ";
        cin >> s.kurs;

        do
        {
            cout << "Спеціальність (0-ME, 1-FI, 2-TN, 3-INF, 4-KN): ";
            cin >> spec;
        } while (spec < 0 || spec > 4);

        s.spec = (Spec)spec;

        cout << "Фізика: ";
        cin >> s.fiz;

        cout << "Математика: ";
        cin >> s.mat;

        switch (s.spec)
        {
        case KN:
            cout << "Програмування: ";
            cin >> s.prog;
            break;

        case INF:
            cout << "Чисельні методи: ";
            cin >> s.chys;
            break;

        case ME:
        case FI:
        case TN:
            cout << "Педагогіка: ";
            cin >> s.ped;
            break;
        }

        fout.write((char*)&s, sizeof(Student));
    }
}

void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary);

    Student s;
    int i = 0;

    string specStr[] = {
        "Математика та економіка",
        "Фізика та інформатика",
        "Трудове навчання",
        "Інформатика",
        "Комп'ютерні науки"
    };

    cout << "Список студентів" << endl;

    cout << string(130, '=') << endl;

    cout << "| " << setw(3) << left << "№"
        << " | " << setw(15) << "Прізвище"
        << " | " << setw(5) << "Курс"
        << " | " << setw(24) << "Спеціальність"
        << " | " << setw(7) << "Фізика"
        << " | " << setw(10) << "Математика"
        << " | " << setw(14) << "Програмування"
        << " | " << setw(12) << "Чис. методи"
        << " | " << setw(12) << "Педагогіка"
        << " |" << endl;

    cout << string(130, '-') << endl;

    while (fin.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(3) << right << ++i
            << " | " << setw(15) << left << s.prizv
            << " | " << setw(5) << s.kurs
            << " | " << setw(24) << specStr[s.spec]
            << " | " << setw(7) << s.fiz
            << " | " << setw(10) << s.mat;

        switch (s.spec)
        {
        case KN:
            cout << " | " << setw(14) << s.prog
                << " | " << setw(12) << ""
                << " | " << setw(12) << "";
            break;

        case INF:
            cout << " | " << setw(14) << ""
                << " | " << setw(12) << s.chys
                << " | " << setw(12) << "";
            break;

        case ME:
        case FI:
        case TN:
            cout << " | " << setw(14) << ""
                << " | " << setw(12) << ""
                << " | " << setw(12) << s.ped;
            break;
        }

        cout << " |" << endl;
    }

    cout << string(130, '=') << endl;
}

double PercentExcellent(char* fname)
{
    ifstream fin(fname, ios::binary);

    Student s;

    int k = 0;
    int N = 0;
    int third;

    while (fin.read((char*)&s, sizeof(Student)))
    {
        N++;

        switch (s.spec)
        {
        case KN:
            third = s.prog;
            break;

        case INF:
            third = s.chys;
            break;

        case ME:
        case FI:
        case TN:
            third = s.ped;
            break;
        }

        if (s.fiz == 5 && s.mat == 5 && third == 5)
        {
            k++;
        }
    }

    if (N == 0)
        return 0;

    return 100.0 * k / N;
}

void PrintExcellentPhysics(char* fname)
{
    ifstream fin(fname, ios::binary);

    Student s;

    while (fin.read((char*)&s, sizeof(Student)))
    {
        if (s.fiz == 5)
        {
            cout << s.prizv << endl;
        }
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];

    cout << "Введіть назву файлу: ";
    cin >> fname;

    int N;

    cout << "Введіть кількість студентів: ";
    cin >> N;

    CreateBIN(fname, N);
    PrintBIN(fname);

    cout << "Відсоток відмінників: "
        << PercentExcellent(fname) << "%" << endl;

    cout << "Студенти, які отримали з фізики оцінку 5:" << endl;

    PrintExcellentPhysics(fname);

    return 0;
}