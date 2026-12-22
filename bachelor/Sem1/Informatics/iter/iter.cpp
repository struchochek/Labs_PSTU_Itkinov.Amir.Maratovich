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

// Преобразованная функция
double phi(double x)
{
    return 1.0 / (3 + sin(3.6 * x));
}

// Проверка наличия корня на отрезке
bool checkRoot(double a, double b)
{
    double fa = F(a);
    double fb = F(b);

    if (fa == 0 || fb == 0)
    {
        return true;
    }

    if ((fa < 0 && fb > 0) || (fa > 0 && fb < 0))
    {
        return true;
    }

    return false;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    double a = 0;
    double b = 0.85;
    double eps = 0.0001;

    int maxIterations = 1000;


    cout << "МЕТОД ИТЕРАЦИЙ" << endl;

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

    // Начальное приближение
    double x0 = (a + b) / 2;

    double x1 = phi(x0);

    int n = 1;

    cout << "Начальное приближение: " << x0 << endl;

    // Цикл итераций
    while (fabs(x1 - x0) > eps && n < maxIterations)
    {
        x0 = x1;

        x1 = phi(x0);

        n++;

    }

    cout << endl;

    // Проверка достижения точности
    if (fabs(x1 - x0) <= eps)
    {
        cout << "Найденный корень: " << x1 << endl;
        cout << "Количество итераций: " << n << endl;
    }
    else
    {
        cout << "Достигнуто максимальное количество итераций";
    }

    return 0;
}