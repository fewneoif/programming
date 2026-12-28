#include <stdio.h>
#include <math.h>
#include <windows.h>
#include <stdlib.h>
#include <conio.h>

double a, b, h;
double integral1, integral2;

int limitsReady = 0;
int stepReady = 0;
int numericalReady = 0;
int exactReady = 0;

// Исходная функция
double FunctionY(double x)
{
    return 2*x*x*x - 2*x*x - x + 5;
}

// Первообразная функции
double Primitive(double x)
{
    return x*x*x*x/2 - 2*x*x*x/3 - x*x/2 + 5*x;
}

// Поиск корня функции
double FindRoot()
{
    double left = -2, right = -1, middle;
    int i;

    for (i = 0; i < 100; i++)
    {
        middle = (left + right) / 2;

        if (FunctionY(left) * FunctionY(middle) <= 0)
            right = middle;
        else
            left = middle;
    }

    return (left + right) / 2;
}

// Ввод пределов
void InputLimits()
{
    double root = FindRoot();

    printf("\nВведите пределы a и b: ");

    if (scanf("%lf %lf", &a, &b) != 2)
    {
        printf("Ошибка ввода!\n");
        return;
    }

    // Берем только участок, где функция неотрицательна
    if (a < root || b <= a)
    {
        printf("Неверные пределы интегрирования!\n");
        printf("a должно быть не меньше %.6f, а b больше a.\n", root);
        return;
    }

    limitsReady = 1;
    numericalReady = 0;
    exactReady = 0;

    printf("Пределы сохранены!\n");
}

// Ввод шага
void InputStep()
{
    printf("\nВведите шаг h: ");

    if (scanf("%lf", &h) != 1 || h <= 0)
    {
        printf("Неверный шаг!\n");
        return;
    }

    stepReady = 1;
    numericalReady = 0;

    printf("Шаг сохранен!\n");
}

// Информация о функции
void ShowInfo()
{
    printf("\nФункция: y = 2*x^3 - 2*x^2 - x + 5\n");
    printf("Корень: %.12f\n", FindRoot());
    printf("Метод: трапеций\n");
    printf("Первообразная: F(x) = x^4/2 - 2*x^3/3 - x^2/2 + 5*x\n");
}

// Метод трапеций
double TrapezoidMethod()
{
    double sum = 0;
    double x1 = a, x2;

    while (x1 < b)
    {
        x2 = x1 + h;

        if (x2 > b)
            x2 = b;

        sum = sum + (FunctionY(x1) + FunctionY(x2))
                    * (x2 - x1) / 2;

        x1 = x2;
    }

    return sum;
}

// Численный расчет площади
void CalculateNumerical()
{
    if (!limitsReady || !stepReady)
    {
        printf("\nСначала введите пределы и шаг!\n");
        return;
    }

    if ((b - a) / h > 1000000)
    {
        printf("\nСлишком маленький шаг!\n");
        return;
    }

    // Берем модуль, чтобы площадь была неотрицательной
    integral2 = fabs(TrapezoidMethod());

    numericalReady = 1;

    printf("\nЧисленная площадь: %.12f\n", integral2);
}

// Точный расчет площади
void CalculateExact()
{
    if (!limitsReady)
    {
        printf("\nСначала введите пределы!\n");
        return;
    }

    // Берем модуль, чтобы площадь не была отрицательной
    integral1 = fabs(Primitive(b) - Primitive(a));

    exactReady = 1;

    printf("\nТочная площадь: %.12f\n", integral1);
}

// Расчет погрешности
void CalculateError()
{
    double error1, error2;

    if (!numericalReady || !exactReady)
    {
        printf("\nСначала выполните оба расчета!\n");
        return;
    }

    error1 = fabs(integral1 - integral2);

    printf("\nАбсолютная погрешность: %.12f\n", error1);

    if (integral1 != 0)
    {
        error2 = error1 / integral1 * 100;
        printf("Относительная погрешность: %.6f %%\n", error2);
    }
    else
        printf("Относительную погрешность вычислить нельзя.\n");
}

// Главная программа
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int choice;

    do
    {
        // Очищаем консоль перед показом нового меню
        system("cls");

        printf("\n========== МЕНЮ ==========\n");
        printf("1. Ввод пределов интегрирования\n");
        printf("2. Ввод шага интегрирования\n");
        printf("3. Информация о функции и корне\n");
        printf("4. Численный расчет площади\n");
        printf("5. Точный расчет площади\n");
        printf("6. Расчет погрешности\n");
        printf("7. Выход\n");

        printf("\nВыберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                InputLimits();
                break;

            case 2:
                InputStep();
                break;

            case 3:
                ShowInfo();
                break;

            case 4:
                CalculateNumerical();
                break;

            case 5:
                CalculateExact();
                break;

            case 6:
                CalculateError();
                break;

            case 7:
                printf("\nПрограмма завершена!\n");
                break;

            default:
                printf("\nНеверный пункт меню!\n");
        }

        // Даем прочитать результат перед обновлением меню
        if (choice != 7)
        {
            printf("\nНажмите любую клавишу для возврата в меню...");
            _getch();
        }

    } while (choice != 7);

    return 0;
}