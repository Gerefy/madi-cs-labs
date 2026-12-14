#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>
#include <algorithm>
#include <windows.h>
#include <conio.h>
#include <clocale>
#include <cstdlib>

using namespace std;

const int MROW = 5;
const int MCOL = 5;


enum ConsoleColor {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3,
    RED = 4, PURPLE = 5, YELLOW = 6, WHITE = 7,
    GRAY = 8, LIGHT_BLUE = 9, LIGHT_GREEN = 10,
    LIGHT_CYAN = 11, LIGHT_RED = 12, LIGHT_PURPLE = 13,
    LIGHT_YELLOW = 14, LIGHT_WHITE = 15
};

void setColor(int textColor, int backgroundColor = BLACK) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole,
        static_cast<WORD>((backgroundColor << 4) | textColor));
}

void clearScreen() {
    system("cls");
}

void waitForKey() {
    cout << "\n";
    setColor(LIGHT_WHITE, BLUE);
    cout << "  Нажмите любую кнопку, чтобы продолжить  ";
    setColor(WHITE, BLACK);
    _getch();
    clearScreen();
}

void showMenu() {
    clearScreen();
    setColor(LIGHT_RED, BLACK);
    cout << "             МЕНЮ ПРИЛОЖЕНИЯ\n\n";
    setColor(LIGHT_WHITE, BLACK);
    cout << "  0 - Информация о программисте\n";
    cout << "  1 - Задание 1\n";
    cout << "  2 - Задание 2\n";
    cout << "  3 - Задание 3\n";
    cout << "  4 - Задание 4\n";
    cout << "  ESC - Выход из программы\n";
    setColor(LIGHT_YELLOW, BLUE);
    cout << "  Нажмите клавишу для выполнения функции  ";
    setColor(LIGHT_WHITE, BLACK);
    cout << "\n\n";
}


double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && isfinite(value)) {
            return value;
        }

        cout << "Ошибка ввода. Введите корректное число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

//1
void task_2_1() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 2.1\n";
    cout << "Даны a, b, d.\n";
    cout << "Если d < a < 15.3: x = 2*a^2 - 3*b^3, y = a - d, k = 1.\n";
    cout << "Иначе: x = sqrt(a - b) + d, y = 10.5*b, k = 2.\n\n";

    double a = readDouble("Введите a = ");
    double b = readDouble("Введите b = ");
    double d = readDouble("Введите d = ");

    double x = 0.0, y = 0.0;
    int k = 0;

    if (d < a && a < 15.3) {
        double p1 = 2.0 * pow(a, 2);
        double p2 = 3.0 * pow(b, 3);

        x = p1 - p2;
        y = a - d;
        k = 1;

        cout << "\nВыбрана первая ветка.\n";
        cout << "2*a^2 = " << p1 << '\n';
        cout << "3*b^3 = " << p2 << '\n';
    } else {
        double underRoot = a - b;

        cout << "\nВыбрана вторая ветка.\n";
        cout << "Подкоренное выражение a - b = " << underRoot << '\n';

        if (underRoot < 0.0) {
            cout << "Ошибка: нельзя извлечь квадратный корень из отрицательного числа.\n";
            return;
        }

        x = sqrt(underRoot) + d;
        y = 10.5 * b;
        k = 2;
    }

    cout << "\nРезультат:\n";
    cout << "x = " << x << '\n';
    cout << "y = " << y << '\n';
    cout << "k = " << k << "\n";
}

// 2
void task_2_2() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 2.2\n";
    cout << "Проверка трех чисел на последовательные члены геометрической прогрессии.\n\n";

    double x1 = readDouble("Введите x1 = ");
    double x2 = readDouble("Введите x2 = ");
    double x3 = readDouble("Введите x3 = ");

    double left = x2 * x2;
    double right = x1 * x3;
    double difference = fabs(left - right);
    double q = 0.0;

    double scale = max({1.0, fabs(left), fabs(right)});
    bool hasZero = (x1 == 0.0 || x2 == 0.0 || x3 == 0.0);
    bool isProgression = !hasZero && difference <= 1e-12 * scale;

    cout << "\nx2^2 = " << left << '\n';
    cout << "x1*x3 = " << right << '\n';
    cout << "Разность = " << difference << '\n';

    if (isProgression) {
        q = x2 / x1;
        cout << "\nЧисла являются последовательными членами геометрической прогрессии.\n";
        cout << "Знаменатель q = " << q << '\n';
    } else {
        if (hasZero) {
            q = 0.0;
            cout << "\nОбнаружен нулевой член. Знаменатель q обнулён: q = 0.\n";
        }
        cout << "Числа не являются последовательными членами геометрической прогрессии "
                "с ненулевыми членами.\n";
    }
}

double sumArray(const double arr[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }
    return sum;
}

//3
void task_3_2() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 3.2\n";
    cout << "Ввод массивов f[14] и l[7].\n\n";

    double f[14], l[7], d[7];

    cout << "Введите 14 элементов массива f:\n";
    for (int i = 0; i < 14; ++i) {
        f[i] = readDouble("f[" + to_string(i + 1) + "] = ");
    }

    cout << "\nВведите 7 элементов массива l:\n";
    for (int i = 0; i < 7; ++i) {
        l[i] = readDouble("l[" + to_string(i + 1) + "] = ");
    }

    double sumF = sumArray(f, 14);
    double sumL = sumArray(l, 7);

    if (l[0] == 0.0) {
        cout << "\nОшибка: l[1] равен нулю, деление невозможно.\n";
        return;
    }

    double S1 = (sumF - sumL) / l[0];

    if (S1 == 0.0) {
        cout << "\nОшибка: S1 равен нулю, деление невозможно.\n";
        return;
    }

    for (int i = 0; i < 7; ++i) {
        d[i] = l[i] / S1;
    }

    double averageF = sumF / 14.0;
    double averageL = sumL / 7.0;
    double Sfl = fabs(averageF - averageL);

    int minIndex = 0;
    int maxIndex = 0;

    for (int i = 1; i < 7; ++i) {
        if (d[i] < d[minIndex]) minIndex = i;
        if (d[i] > d[maxIndex]) maxIndex = i;
    }

    cout << "\nСумма массива f = " << sumF << '\n';
    cout << "Сумма массива l = " << sumL << '\n';
    cout << "S1 = " << S1 << '\n';

    cout << "Массив d до изменения: ";
    for (double value : d) cout << value << ' ';
    cout << "\nСреднее f = " << averageF << '\n';
    cout << "Среднее l = " << averageL << '\n';
    cout << "Sfl = " << Sfl << '\n';

    cout << "Максимальный элемент d[" << maxIndex + 1 << "] = " << d[maxIndex] << '\n';
    cout << "Минимальный элемент d[" << minIndex + 1 << "] = " << d[minIndex] << '\n';

    d[maxIndex] -= Sfl;
    d[minIndex] += Sfl;

    cout << "\nИтоговый массив d: ";
    for (double value : d) cout << value << ' ';
    cout << '\n';
}


void printMatrix(const double matrix[MROW][MCOL], const string& title) {
    cout << "\n" << title << ":\n";
    cout << fixed << setprecision(2);

    cout << "       ";
    for (int c = 0; c < MCOL; ++c) {
        cout << setw(10) << "C" + to_string(c + 1);
    }
    cout << '\n';

    for (int r = 0; r < MROW; ++r) {
        cout << "R" << r + 1 << "   ";
        for (int c = 0; c < MCOL; ++c) {
            cout << setw(10) << matrix[r][c];
        }
        cout << '\n';
    }
    cout << defaultfloat;
}

// 4
void task_4() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 4\n";
    cout << "Введите матрицу 5x5.\n";
    cout << "Отрицательные элементы в строках после строки с максимумом "
            "будут заменены квадратами.\n\n";

    double matrix[MROW][MCOL];

    for (int r = 0; r < MROW; ++r) {
        for (int c = 0; c < MCOL; ++c) {
            matrix[r][c] = readDouble(
                "M[" + to_string(r + 1) + "][" + to_string(c + 1) + "] = "
            );
        }
    }

    double maximum = matrix[0][0];
    int maxRow = 0;
    int maxCol = 0;

    for (int r = 0; r < MROW; ++r) {
        for (int c = 0; c < MCOL; ++c) {
            if (matrix[r][c] > maximum) {
                maximum = matrix[r][c];
                maxRow = r;
                maxCol = c;
            }
        }
    }

    double result[MROW][MCOL];

    for (int r = 0; r < MROW; ++r) {
        for (int c = 0; c < MCOL; ++c) {
            result[r][c] = matrix[r][c];
            if (r > maxRow && result[r][c] < 0.0) {
                result[r][c] *= result[r][c];
            }
        }
    }

    printMatrix(matrix, "Исходная матрица");
    cout << "\nМаксимальный элемент = " << maximum
         << " (строка " << maxRow + 1
         << ", столбец " << maxCol + 1 << ")\n";

    printMatrix(result, "Новая матрица");
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    char choice = 0;

    do {
        showMenu();
        choice = static_cast<char>(_getch());

        switch (choice) {
        case '0':
            clearScreen();
            setColor(LIGHT_CYAN, BLACK);
            cout << "Информация о программисте:\n\n";
            setColor(LIGHT_WHITE, BLACK);
            cout << "Выполнил: Меркушин Дмитрий Алексеевич\n";
            cout << "Группа: 1бИТСн3\n";
            cout << "Вариант: 7\n";
            waitForKey();
            break;
        case '1':
            clearScreen();
            task_2_1();
            waitForKey();
            break;
        case '2':
            clearScreen();
            task_2_2();
            waitForKey();
            break;
        case '3':
            clearScreen();
            task_3_2();
            waitForKey();
            break;
        case '4':
            clearScreen();
            task_4();
            waitForKey();
            break;
        case 27:
            clearScreen();
            cout << "Выход из программы.\n";
            break;
        }
    } while (choice != 27);

    setColor(WHITE, BLACK);
    return 0;
}
