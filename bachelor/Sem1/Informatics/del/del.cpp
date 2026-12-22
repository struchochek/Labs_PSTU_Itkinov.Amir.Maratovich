#include <iostream>
#include <cmath>
#include <iomanip>
#include <windows.h>

using namespace std;

// Исходная функция
double F(double x)
{
    return x - 1.0 / (3 + sin(3.6 * x));
}

// Проверка наличия корня на отрезке
bool checkRoot(double a, double b)
{
    double fa = F(a);
    double fb = F(b);

    if (fa == 0 || fb == 0)
        return true;

    if ((fa < 0 && fb > 0) || (fa > 0 && fb < 0))
        return true;

    return false;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    double a = 0;
    double b = 0.85;
    double eps = 0.0001;

    int n = 0;
    int maxIterations = 1000;

    cout << "МЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ" << endl;

    // Проверка границ отрезка
    if (a >= b)
    {
        cout << "Ошибка: неправильный отрезок";
        return 0;
    }

    // Проверка наличия корня
    if (!checkRoot(a, b))
    {
        cout << "На концах отрезка нет смены знака функции";
        return 0;
    }

    // Проверка корня на границах
    if (F(a) == 0)
    {
        cout << "Найденный корень: " << a;
        return 0;
    }

    if (F(b) == 0)
    {
        cout << "Найденный корень: " << b;
        return 0;
    }

    double c;

    // Цикл деления отрезка
    while (fabs(b - a) > eps && n < maxIterations)
    {
        // Находим середину отрезка
        c = (a + b) / 2;

        n++;

        // Определяем, в какой половине находится корень
        if (F(c) == 0)
        {
            a = c;
            b = c;
            break;
        }
        else if (F(a) * F(c) < 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
    }

    cout << endl;

    if (fabs(b - a) <= eps)
    {
        c = (a + b) / 2;

        cout << "Найденный корень: " << c << endl;
        cout << "Количество итераций: " << n << endl;
    }
    else
    {
        cout << "Достигнуто максимальное количество итераций";
    }

    return 0;
}