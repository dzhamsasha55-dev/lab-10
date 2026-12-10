// ЛР 10.2, варіант 7. Впорядкування та бінарний пошук в масиві структур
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

// Перетворює прізвище (UTF-8) на ключ за українською абеткою.
string UkrKey(const string& s)
{
    const string up = "АБВГҐДЕЄЖЗИІЇЙКЛМНОПРСТУФХЦЧШЩЬЮЯ";
    const string low = "абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";
    string key;
    for (size_t i = 0; i < s.length(); i++)
    {
        if ((unsigned char)s[i] < 128)
        {
            key += s[i];
            continue;
        }
        string letter = s.substr(i, 2);
        size_t pos = up.find(letter);
        if (pos == string::npos)
            pos = low.find(letter);
        if (pos != string::npos)
            key += (char)('A' + pos / 2);
        i++;
    }
    return key;
}

// Порівнює ключі: спеціальність, третя оцінка, прізвище. Повертає -1, 0 або 1.
int Compare(const Student& s, Spec spec, int third, const string& name)
{
    if (s.spec != spec)
        return s.spec < spec ? -1 : 1;
    if (Third(s) != third)
        return Third(s) < third ? -1 : 1;
    string a = UkrKey(s.prizv), b = UkrKey(name);
    if (a != b)
        return a < b ? -1 : 1;
    return 0;
}

// Фізичне впорядкування масиву (метод бульбашки).
void Sort(Student* p, int n)
{
    for (int i = 1; i < n; i++)
        for (int j = 0; j < n - i; j++)
            if (Compare(p[j], p[j + 1].spec, Third(p[j + 1]), p[j + 1].prizv) > 0)
            {
                Student tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
}

// Індексне впорядкування (метод вставки), масив не змінюється.
void IndexSort(Student* p, int* I, int n)
{
    for (int i = 0; i < n; i++)
        I[i] = i;
    for (int i = 1; i < n; i++)
    {
        int value = I[i];
        int j = i - 1;
        while (j >= 0 && Compare(p[I[j]], p[value].spec, Third(p[value]), p[value].prizv) > 0)
        {
            I[j + 1] = I[j];
            j--;
        }
        I[j + 1] = value;
    }
}

// Виводить масив у порядку, заданому індексним масивом.
void PrintIndexed(Student* p, int* I, int n)
{
    for (int i = 0; i < n; i++)
        cout << p[I[i]].prizv << " | " << specName[p[I[i]].spec] << " | " << Third(p[I[i]]) << endl;
}

// Бінарний пошук у впорядкованому масиві. Повертає індекс або -1.
int BinSearch(Student* p, int n, const string& name, Spec spec, int third)
{
    int L = 0, R = n - 1;
    while (L <= R)
    {
        int m = (L + R) / 2;
        int c = Compare(p[m], spec, third, name);
        if (c == 0)
            return m;
        if (c < 0)
            L = m + 1;
        else
            R = m - 1;
    }
    return -1;
}
