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

#define MROW 5
#define MCOL 5
#define PAUSE _getch()
#define ClearCin cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n')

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

COORD GetCursorPosition() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.dwCursorPosition;
}

void SetCursorPosition(short y, short x) {
    COORD coord = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void SPACEBACK(int count) {
    COORD crd = GetCursorPosition();
    for (int i = 0; i < count; i++) cout << ' ';
    SetCursorPosition(crd.Y, crd.X);
}

typedef struct _MATRIX {
    double nMatrix[MROW][MCOL]{};
    int nRow{}, nCol{};

    int InputMatrFromKb(int pindx, int pindy);
    void OutputMatrixGraf(string pstitle, int pindx, int pindy);
} MATRIX;

int _MATRIX::InputMatrFromKb(int pindx, int pindy) {
    cout << "Введите данные матрицы " << MROW << "x" << MCOL << "\n";
    COORD crd = GetCursorPosition();
    unsigned char ch = 0;
    char sText[64]{}, sTitle[64] = "Исходная матрица";

    OutputMatrixGraf(sTitle, pindx, pindy);

    for (int r = 0; r < MROW; r++) {
        for (int c = 0; c < MCOL; c++) {
            SetCursorPosition(crd.Y, 0);
            SPACEBACK(100);
            sprintf_s(sText, "Matr[%i][%i]=", r + 1, c + 1);
            cout << sText;
            cin >> nMatrix[r][c];

            if (cin.fail()) {
                cout << " Ошибка ввода!!! ESC для выхода из режима ввода данных.";
                ch = _getch();
                switch (ch) {
                case 27:
                    return -1;
                default:
                    c--;
                }
                ClearCin;
            }
            OutputMatrixGraf(sTitle, pindx, pindy);
        }
    }
    return 0;
}

void _MATRIX::OutputMatrixGraf(string pstitle, int pindx, int pindy) {
    HANDLE hwnd = GetStdHandle(STD_OUTPUT_HANDLE);
    HWND consoleWnd = GetConsoleWindow();
    HDC hdc = GetDC(consoleWnd);

    CONSOLE_FONT_INFO confi{};
    GetCurrentConsoleFont(hwnd, false, &confi);
    if (confi.dwFontSize.X == 0) confi.dwFontSize.X = 8;
    if (confi.dwFontSize.Y == 0) confi.dwFontSize.Y = 16;

    COORD cxy = GetCursorPosition();

    int indentY = (pindy < 0) ? confi.dwFontSize.Y * (cxy.Y + 1) : pindy;
    int indentX = (pindx < 0) ? confi.dwFontSize.X * (cxy.X + 5) : pindx;

    HFONT hfont = CreateFontA(34, 0, 0, 0, FW_NORMAL, false, false, false, RUSSIAN_CHARSET,
        OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH,
        "Times New Roman");
    HFONT holdfont = (HFONT)SelectObject(hdc, hfont);

    SetTextColor(hdc, RGB(0, 255, 255));
    SetBkColor(hdc, RGB(0, 0, 0));
    TextOutA(hdc, indentX, indentY, pstitle.c_str(), (int)pstitle.length());
    SelectObject(hdc, holdfont);
    DeleteObject(hfont);

    indentY += 34;

    int cellW = 5 * confi.dwFontSize.X;
    int cellH = 2 * confi.dwFontSize.Y;
    int tableW = (MCOL + 1) * cellW;
    int tableH = (MROW + 1) * cellH;

    HPEN hpen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    LOGBRUSH lgbr{ PS_SOLID, RGB(54, 54, 54), 0 };
    HBRUSH hbrush = CreateBrushIndirect(&lgbr);
    HBRUSH oldbrush = (HBRUSH)SelectObject(hdc, hbrush);
    HPEN oldpen = (HPEN)SelectObject(hdc, hpen);

    Rectangle(hdc, indentX, indentY, indentX + tableW, indentY + tableH);

    for (int i = 1; i <= MROW; i++) {
        MoveToEx(hdc, indentX, indentY + i * cellH, NULL);
        LineTo(hdc, indentX + tableW, indentY + i * cellH);
    }
    for (int j = 1; j <= MCOL; j++) {
        MoveToEx(hdc, indentX + j * cellW, indentY, NULL);
        LineTo(hdc, indentX + j * cellW, indentY + tableH);
    }

    SetBkColor(hdc, RGB(54, 54, 54));
    SIZE sz{};
    char txt[30]{};
    int ny = indentY;

    SetTextColor(hdc, RGB(0, 255, 255));
    for (int j = 0; j < MCOL; j++) {
        int nx = indentX + (j + 1) * cellW;
        sprintf_s(txt, "C%d", j + 1);
        GetTextExtentPoint32A(hdc, txt, (int)strlen(txt), &sz);
        TextOutA(hdc, nx + (cellW - sz.cx) / 2, ny + (cellH - sz.cy) / 2, txt, (int)strlen(txt));
    }

    for (int i = 0; i < MROW; i++) {
        SetTextColor(hdc, RGB(0, 255, 255));
        sprintf_s(txt, "R%d", i + 1);
        GetTextExtentPoint32A(hdc, txt, (int)strlen(txt), &sz);
        TextOutA(hdc, indentX + (cellW - sz.cx) / 2, ny + (i + 1) * cellH + (cellH - sz.cy) / 2, txt, (int)strlen(txt));

        SetTextColor(hdc, RGB(255, 255, 255));
        for (int j = 0; j < MCOL; j++) {
            int nx = indentX + (j + 1) * cellW;
            sprintf_s(txt, "%5.1f", nMatrix[i][j]);
            GetTextExtentPoint32A(hdc, txt, (int)strlen(txt), &sz);
            TextOutA(hdc, nx + (cellW - sz.cx) / 2, ny + (i + 1) * cellH + (cellH - sz.cy) / 2, txt, (int)strlen(txt));
        }
    }

    SelectObject(hdc, oldpen);
    SelectObject(hdc, oldbrush);
    DeleteObject(hpen);
    DeleteObject(hbrush);
    ReleaseDC(consoleWnd, hdc);
}

int task_4() {
    cout << "Лабораторная работа. Вариант 7. Задание 4\n";
    cout << "Замена отрицательных элементов в строках после максимума их квадратами.\n\n";

    MATRIX matr, newmatr;

    if (matr.InputMatrFromKb(200, 140) < 0) {
        cout << "\nОшибка ввода данных матрицы. Расчет задания прерван!\n";
        return -1;
    }

    double mmax = matr.nMatrix[0][0];
    int maxRow = 0, maxCol = 0;

    for (int r = 0; r < MROW; r++) {
        for (int c = 0; c < MCOL; c++) {
            if (matr.nMatrix[r][c] > mmax) {
                mmax = matr.nMatrix[r][c];
                maxRow = r;
                maxCol = c;
            }
        }
    }

    newmatr = matr;
    for (int r = 0; r < MROW; r++) {
        for (int c = 0; c < MCOL; c++) {
            if (r > maxRow && newmatr.nMatrix[r][c] < 0) {
                newmatr.nMatrix[r][c] = newmatr.nMatrix[r][c] * newmatr.nMatrix[r][c];
            }
        }
    }

    cout << "\nМаксимальный элемент = " << mmax
         << " (строка " << maxRow + 1 << ", столбец " << maxCol + 1 << ")\n";

    newmatr.OutputMatrixGraf("Новая матрица", 200, 380);

    SetCursorPosition(26, 0);
    return 0;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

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
