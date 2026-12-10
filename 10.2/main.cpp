// ЛР 10.2, варіант 7. Впорядкування та бінарний пошук в масиві структур
// Виконав: Джамалов Олександр Олегович, група РІ-11
#include "functions.hpp"

int main()
{
    int n = ReadInt("Кількість студентів: ", 1, 100);
    Student* p = new Student[n];
    int* I = new int[n];
    Create(p, n);

    int item = 1;
    while (item != 0)
    {
        cout << endl << "1 - таблиця, 2 - фізичне впорядкування, 3 - індексне впорядкування," << endl;
        cout << "4 - бінарний пошук, 0 - вихід" << endl;
        item = ReadInt("Пункт: ", 0, 4);
        if (cin.eof())
            item = 0;
        if (item == 1)
            Print(p, n);
        else if (item == 2)
        {
            Sort(p, n);
            Print(p, n);
        }
        else if (item == 3)
        {
            IndexSort(p, I, n);
            PrintIndexed(p, I, n);
        }
        else if (item == 4)
        {
            string name;
            cout << "Прізвище: ";
            cin >> name;
            Spec spec = (Spec)ReadInt("Спеціальність (0-4): ", 0, 4);
            int third = ReadInt("Третя оцінка: ", 1, 5);
            Sort(p, n);
            int found = BinSearch(p, n, name, spec, third);
            if (found >= 0)
                cout << "Такий студент навчається, номер після впорядкування: " << found + 1 << endl;
            else
                cout << "Такого студента немає" << endl;
        }
    }
    delete[] p;
    delete[] I;
    return 0;
}
