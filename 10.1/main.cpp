// ЛР 10.1, варіант 7. Послідовний пошук в масиві структур
// Виконав: Джамалов Олександр Олегович, група РІ-11
#include "functions.hpp"

int main()
{
    int n = ReadInt("Кількість студентів: ", 1, 100);
    Student* p = new Student[n];
    Create(p, n);
    Print(p, n);
    cout << endl << "Середні бали:" << endl;
    PrintAverages(p, n);
    cout << "З фізики 5 або 4: " << PercentPhysics(p, n) << "%" << endl;
    delete[] p;
    return 0;
}
