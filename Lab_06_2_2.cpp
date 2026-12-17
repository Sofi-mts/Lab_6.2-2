// Lab_06_2_2.cpp
// Лабораторна робота № 6.2. Опрацювання одновимірних масивів.
// Рекурсивний спосіб. Варіант 8.
// Кучер Софія
//
// Написати функцію, яка міняє місцями елементи одновимірного масиву (вектора) a
// із n елементів цілого типу так, щоб вони розмістилися в зворотному порядку:
// a[n], a[n-1], ..., a[2], a[1].

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

// формування масиву випадковими числами з діапазону [Low, High]
// (i – номер елемента, який заповнюється на поточному рівні рекурсії)
void Create(int* a, const int size, const int Low, const int High, int i)
{
    a[i] = Low + rand() % (High - Low + 1);
    if (i < size - 1)
        Create(a, size, Low, High, i + 1);
}

// виведення масиву в рядок
void Print(int* a, const int size, int i)
{
    cout << setw(4) << a[i];
    if (i < size - 1)
        Print(a, size, i + 1);
    else
        cout << endl;
}

// розміщення елементів масиву в зворотному порядку:
// міняємо місцями a[i] і a[j], далі – пару (i + 1, j - 1),
// доки індекси не зустрінуться посередині масиву
void Reverse(int* a, const int i, const int j)
{
    if (i < j)
    {
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
        Reverse(a, i + 1, j - 1);
    }
}

int main()
{
    srand((unsigned)time(NULL));    // ініціалізація генератора випадкових чисел

    const int n = 15;
    int a[n];

    int Low  = -50;
    int High = 50;

    Create(a, n, Low, High, 0);
    Print(a, n, 0);

    Reverse(a, 0, n - 1);
    Print(a, n, 0);

    system("pause");    // щоб вікно не закривалося одразу
    return 0;
}
