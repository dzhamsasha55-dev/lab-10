// ЛР 10.2, варіант 7. Впорядкування та бінарний пошук в масиві структур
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
    Student p[4] = { Make("Яцків", KN, 5, 4, 5), Make("Іваненко", KN, 4, 4, 3), Make("Бойко", INF, 3, 5, 5), Make("Гнатів", KN, 5, 5, 3) };
    int I[4];
    IndexSort(p, I, 4);
    assert(I[0] == 2 && I[1] == 3 && I[2] == 1 && I[3] == 0);
    cout << "IndexSort: OK" << endl;
    Sort(p, 4);
    assert(p[0].prizv == "Бойко" && p[1].prizv == "Гнатів" && p[2].prizv == "Іваненко" && p[3].prizv == "Яцків");
    cout << "Sort: OK" << endl;
    assert(BinSearch(p, 4, "Іваненко", KN, 3) == 2);
    assert(BinSearch(p, 4, "Іваненко", KN, 5) == -1);
    cout << "BinSearch: OK" << endl;
    cout << "Усі тести пройдено" << endl;
    return 0;
}
