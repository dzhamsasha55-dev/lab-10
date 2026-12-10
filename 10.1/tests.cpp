// ЛР 10.1, варіант 7. Послідовний пошук в масиві структур
// Виконав: Джамалов Олександр Олегович, група РІ-11
#include "functions.hpp"
#include <cassert>
#include <cmath>

// Створює запис для тесту.
Student Make(const string& name, Spec spec, int fiz, int mat, int third)
{
    Student s;
    s.prizv = name;
    s.kurs = 1;
    s.spec = spec;
    s.fiz = fiz;
    s.mat = mat;
    SetThird(s, third);
    return s;
}

int main()
{
    Student p[4] = { Make("A", KN, 5, 4, 3), Make("B", INF, 4, 4, 4), Make("C", ME, 3, 5, 5), Make("D", FI, 2, 3, 4) };
    assert(fabs(Average(p[0]) - 4.0) < 1e-9);
    cout << "Average: OK" << endl;
    assert(fabs(PercentPhysics(p, 4) - 50.0) < 1e-9);
    cout << "PercentPhysics: OK" << endl;
    cout << "Усі тести пройдено" << endl;
    return 0;
}
