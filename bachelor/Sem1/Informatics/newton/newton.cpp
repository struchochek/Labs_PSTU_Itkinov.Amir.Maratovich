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

// Первая производная
double F1(double x)
{
    return 1 + (3.6 * cos(3.6 * x)) /
        pow(3 + sin(3.6 * x), 2);
}

// Вторая производная
double F2(double x)
{
    return (-12.96 * sin(3.6 * x)) /
        pow(3 + sin(3.6 * x), 2)
        - (25.92 * pow(cos(3.6 * x), 2)) /
        pow(3 + sin(3.6 * x), 3);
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

    int maxIterations = 1000;

    cout << "МЕТОД НЬЮТОНА" << endl;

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

    // Выбор начального приближения
    double x0;

    if (F(a) * F2(a) > 0)
        x0 = a;
    else
        x0 = b;

    cout << "Начальное приближение: " << x0 << endl;

    double x1;
    int n = 0;
    double difference;

    do
    {
        x1 = x0 - F(x0) / F1(x0);

        difference = fabs(x1 - x0);

        n++;

        x0 = x1;

    } while (difference > eps && n < maxIterations);

    cout << endl;

    
    cout << "Найденный корень: " << x1 << endl;
    cout << "Количество итераций: " << n << endl;
    return 0;
}