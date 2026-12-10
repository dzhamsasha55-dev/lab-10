// ЛР 10.1, варіант 7. Послідовний пошук в масиві структур
// Виконав: Джамалов Олександр Олегович, група РІ-11
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Спеціальності перелічені в алфавітному порядку назв.
enum Spec { INF, KN, ME, TN, FI };

const string specName[] = { "Інформатика", "Комп'ютерні науки", "Математика та економіка", "Трудове навчання", "Фізика та інформатика" };

struct Student
{
    string prizv; // прізвище
    int kurs;     // курс
    Spec spec;    // спеціальність
    int fiz;      // оцінка з фізики
    int mat;      // оцінка з математики
    union
    {
        int prog; // програмування (Комп'ютерні науки)
        int chys; // чисельні методи (Інформатика)
        int ped;  // педагогіка (інші спеціальності)
    };
};

// Повертає оцінку з третього (профільного) предмета.
int Third(const Student& s)
{
    if (s.spec == KN)
        return s.prog;
    if (s.spec == INF)
        return s.chys;
    return s.ped;
}

// Записує оцінку з третього предмета у відповідне поле об'єднання.
void SetThird(Student& s, int value)
{
    if (s.spec == KN)
        s.prog = value;
    else if (s.spec == INF)
        s.chys = value;
    else
        s.ped = value;
}

// Зчитує ціле число з діапазону [low, high], повторює при помилці.
int ReadInt(const string& prompt, int low, int high)
{
    int v = low;
    cout << prompt;
    while (!(cin >> v) || v < low || v > high)
    {
        if (cin.eof())
            return low;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка, повторіть: ";
    }
    return v;
}

// Вводить дані про n студентів.
void Create(Student* p, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Студент " << i + 1 << ". Прізвище: ";
        cin >> p[i].prizv;
        p[i].kurs = ReadInt("Курс (1-6): ", 1, 6);
        p[i].spec = (Spec)ReadInt("Спеціальність (0-Інф, 1-КН, 2-МЕ, 3-ТН, 4-ФІ): ", 0, 4);
        p[i].fiz = ReadInt("Фізика: ", 1, 5);
        p[i].mat = ReadInt("Математика: ", 1, 5);
        SetThird(p[i], ReadInt("Третій предмет: ", 1, 5));
        cout << endl;
    }
}

// Доповнює рядок пробілами до ширини w (враховує UTF-8).
string Pad(const string& s, int w)
{
    int len = 0;
    for (size_t i = 0; i < s.length(); i++)
        if (((unsigned char)s[i] & 0xC0) != 0x80)
            len++;
    return s + string(len < w ? w - len : 0, ' ');
}

// Оцінка у клітинку таблиці, якщо вона стосується цієї спеціальності.
string Cell(bool filled, int mark)
{
    return filled ? to_string(mark) : "";
}

// Виводить масив структур у вигляді таблиці.
void Print(Student* p, int n)
{
    cout << "| № | Прізвище    | Курс | Спеціальність           | Фіз | Мат | Прог | Чис | Пед |" << endl;
    for (int i = 0; i < n; i++)
    {
        bool kn = p[i].spec == KN, inf = p[i].spec == INF;
        cout << "| " << Pad(to_string(i + 1), 2) << "| " << Pad(p[i].prizv, 12) << "| " << Pad(to_string(p[i].kurs), 5);
        cout << "| " << Pad(specName[p[i].spec], 24) << "| " << Pad(to_string(p[i].fiz), 4) << "| " << Pad(to_string(p[i].mat), 4);
        cout << "| " << Pad(Cell(kn, Third(p[i])), 5) << "| " << Pad(Cell(inf, Third(p[i])), 4) << "| " << Pad(Cell(!kn && !inf, Third(p[i])), 4) << "|" << endl;
    }
}

// Середній бал студента.
double Average(const Student& s)
{
    return (s.fiz + s.mat + Third(s)) / 3.0;
}

// Виводить прізвище і середній бал кожного студента.
void PrintAverages(Student* p, int n)
{
    for (int i = 0; i < n; i++)
        cout << p[i].prizv << ": " << fixed << setprecision(2) << Average(p[i]) << endl;
}

// Процент студентів з оцінкою 5 або 4 з фізики.
double PercentPhysics(Student* p, int n)
{
    int k = 0;
    for (int i = 0; i < n; i++)
        if (p[i].fiz == 5 || p[i].fiz == 4)
            k++;
    return 100.0 * k / n;
}
