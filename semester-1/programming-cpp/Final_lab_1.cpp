#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>
#include <algorithm>
#define NOMINMAX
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
    setColor(LIGHT_CYAN, BLACK);
    cout << "             МЕНЮ ПРИЛОЖЕНИЯ\n\n";
    setColor(BLUE, BLACK);
    cout << "  0 - Информация о программисте\n";
    setColor(LIGHT_WHITE, BLACK);
    cout << "  1 - Задание 1\n";
    cout << "  2 - Задание 2\n";
    cout << "  3 - Задание 3\n";
    cout << "  4 - Задание 4\n";
    setColor(RED, BLACK);
    cout << "  ESC - Выход из программы\n";
    setColor(LIGHT_PURPLE, GRAY);
    cout << "  Нажмите клавишу для выполнения функции  ";
    setColor(LIGHT_WHITE, BLACK);
    cout << "\n\n";
}
 
double readDouble(const string& p) {
    double value;
    while (true) {
        cout << p;
        if (cin >> value && isfinite(value)) {
            return value;
        }
        cout << "Ошибка ввода. Введите корректное число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
 
void task_2_1() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 1. Меркушин Дмитрий\n";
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
    }
    else {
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
    cout << "\nЛабораторная работа. Вариант 7. Задание 2. Меркушин Дмитрий\n";
    cout << "Проверка трех чисел на последовательные члены геометрической прогрессии.\n\n";
 
    double x1 = readDouble("Введите x1 = ");
    double x2 = readDouble("Введите x2 = ");
    double x3 = readDouble("Введите x3 = ");
 
    double left = x2 * x2;
    double right = x1 * x3;
    double difference = fabs(left - right);
    double q = 0.0;
 
    double scale = max({ 1.0, fabs(left), fabs(right) });
    bool hasZero = (x1 == 0.0 || x2 == 0.0 || x3 == 0.0);
    bool isProgression = !hasZero && difference <= 1e-12 * scale;
 
    cout << "\nx2^2 = " << left << '\n';
    cout << "x1*x3 = " << right << '\n';
    cout << "Разность = " << difference << '\n';
 
    if (isProgression) {
        q = x2 / x1;
        cout << "\nЧисла являются последовательными членами геометрической прогрессии.\n";
        cout << "Знаменатель q = " << q << '\n';
    }
    else {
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
    cout << "\nЛабораторная работа. Вариант 7. Задание 3. Меркушин Дмитрий\n";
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
 
// 4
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
 
int MATRIX::InputMatrFromKb(int pindx, int pindy) {
    // 1. Ввод количества строк и столбцов с проверкой
    do {
        cout << "Введите количество строк (от 1 до " << MROW << "): ";
        cin >> nRow;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(32767, '\n');
            nRow = 0;
        }
    } while (nRow < 1 || nRow > MROW);
 
    do {
        cout << "Введите количество столбцов (от 1 до " << MCOL << "): ";
        cin >> nCol;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(32767, '\n');
            nCol = 0;
        }
    } while (nCol < 1 || nCol > MCOL);
 
    cout << "Введите данные матрицы " << nRow << "x" << nCol << "\n";
    COORD crd = GetCursorPosition();
    unsigned char ch = 0;
    char sText[64]{}, sTitle[64] = "Исходная матрица";
 
    OutputMatrixGraf(sTitle, pindx, pindy);
 
    // 2. Циклы теперь идут до nRow и nCol вместо MROW и MCOL
    for (int r = 0; r < nRow; r++) {
        for (int c = 0; c < nCol; c++) {
            SetCursorPosition(crd.Y, 0);
            SPACEBACK(100);
            sprintf_s(sText, "Matr[%i][%i]=", r + 1, c + 1);
            cout << sText;
            cin >> nMatrix[r][c];
 
            if (cin.fail()) {
                cout << "Ошибка ввода !!! ESC для выхода из режима ввода ...";
                ch = _getch();
                cin.clear();
                cin.ignore(32767, '\n');
                if (ch == 27) return 0; // выход по ESC
                c--; // повторяем ввод этой же ячейки
                continue;
            }
            cin.ignore(32767, '\n');
            OutputMatrixGraf(sTitle, pindx, pindy);
        }
    }
    return 1;
}
 
void MATRIX::OutputMatrixGraf(string pstitle, int pindx, int pindy) {
    HANDLE hwnd = GetStdHandle(STD_OUTPUT_HANDLE);
    HWND consoleWnd = GetConsoleWindow();
    HDC hdc = GetDC(consoleWnd);
 
    CONSOLE_FONT_INFO confi{};
    GetCurrentConsoleFont(hwnd, false, &confi);
    if (confi.dwFontSize.X == 0) confi.dwFontSize.X = 8;
    if (confi.dwFontSize.Y == 0) confi.dwFontSize.Y = 16;
 
    int cellW = 7 * confi.dwFontSize.X;
    int cellH = 2 * confi.dwFontSize.Y;
    int tableW = (nCol + 1) * cellW;
    int tableH = (nRow + 1) * cellH;
    
    // Заголовок таблицы
    HFONT hfont = CreateFontA(28, 0, 0, 0, FW_NORMAL, false, false, false, RUSSIAN_CHARSET,
        OUT_OUTLINE_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH,
        "Times New Roman");
    HFONT holdfont = (HFONT)SelectObject(hdc, hfont);
 
    SetTextColor(hdc, RGB(0, 255, 255));
    SetBkMode(hdc, TRANSPARENT);
    TextOutA(hdc, pindx, pindy, pstitle.c_str(), (int)pstitle.length());
    SelectObject(hdc, holdfont);
    DeleteObject(hfont);
 
    int indentY = pindy + 32;
    int indentX = pindx;
 
    // Тёмно-серый фон и белая рамка
    HPEN hpen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    LOGBRUSH lgbr{ PS_SOLID, RGB(54, 54, 54), 0 };
    HBRUSH hbrush = CreateBrushIndirect(&lgbr);
    HBRUSH oldbrush = (HBRUSH)SelectObject(hdc, hbrush);
    HPEN oldpen = (HPEN)SelectObject(hdc, hpen);
 
    Rectangle(hdc, indentX, indentY, indentX + tableW, indentY + tableH);
 
    // Сетка таблицы (по nRow и nCol)
    for (int i = 1; i <= nRow; i++) {
        MoveToEx(hdc, indentX, indentY + i * cellH, NULL);
        LineTo(hdc, indentX + tableW, indentY + i * cellH);
    }
    for (int j = 1; j <= nCol; j++) {
        MoveToEx(hdc, indentX + j * cellW, indentY, NULL);
        LineTo(hdc, indentX + j * cellW, indentY + tableH);
    }
 
    SIZE sz{};
    char txt[32]{};
    int ny = indentY;
 
    // Заголовки столбцов C1..Cn (голубой цвет, по центру)
    SetTextColor(hdc, RGB(0, 255, 255));
    for (int j = 0; j < nCol; j++) {
        int nx = indentX + (j + 1) * cellW;
        sprintf_s(txt, "C%d", j + 1);
        GetTextExtentPoint32A(hdc, txt, (int)strlen(txt), &sz);
        TextOutA(hdc, nx + (cellW - sz.cx) / 2, ny + (cellH - sz.cy) / 2, txt, (int)strlen(txt));
    }
 
    // Заголовки строк R1..Rn и значения элементов (белый цвет, по центру)
    for (int i = 0; i < nRow; i++) {
        SetTextColor(hdc, RGB(0, 255, 255));
        sprintf_s(txt, "R%d", i + 1);
        GetTextExtentPoint32A(hdc, txt, (int)strlen(txt), &sz);
        TextOutA(hdc, indentX + (cellW - sz.cx) / 2, ny + (i + 1) * cellH + (cellH - sz.cy) / 2, txt, (int)strlen(txt));
 
        SetTextColor(hdc, RGB(255, 255, 255));
        for (int j = 0; j < nCol; j++) {
            int nx = indentX + (j + 1) * cellW;
            sprintf_s(txt, "%.2f", nMatrix[i][j]);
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
 
void task_4() {
    system("cls");
    cout << "Задание 4 (Вариант 7): Заменить отрицательные элементы в строках,\n"
        << "расположенных после строки с единственным максимальным элементом, их квадратами.\n\n";
 
    MATRIX M;
    // Координаты: левая и правая таблицы рядом, чтобы не перекрывать текст
    int x1 = 620, y1 = 150;
    int x2 = 620, y2 = 380;
 
    if (M.InputMatrFromKb(x1, y1) == 0) {
        cout << "\nВвод прерван пользователем.\n";
        return;
    }
 
    // Поиск максимального элемента и подсчет его вхождений
    double maxVal = M.nMatrix[0][0];
    int maxRow = 0;
    int countMax = 0;
 
    for (int r = 0; r < M.nRow; r++) {
        for (int c = 0; c < M.nCol; c++) {
            if (M.nMatrix[r][c] > maxVal + 1e-9) {
                maxVal = M.nMatrix[r][c];
                maxRow = r;
                countMax = 1;
            }
            else if (fabs(M.nMatrix[r][c] - maxVal) < 1e-9) {
                countMax++;
            }
        }
    }
 
    // Опускаем курсор ниже таблиц, чтобы текст результата не залез на рисунок
    SetCursorPosition(26, 0);
    cout << "Максимальный элемент: " << maxVal << " (встречается раз: " << countMax << ")\n";
 
    if (countMax > 1) {
        cout << "Максимум не единственный. Матрица остается без изменений.\n";
    }
    else if (maxRow == M.nRow - 1) {
        cout << "Максимум находится в последней строке (" << maxRow + 1 << "). Строк после нее нет.\n";
    }
    else {
        cout << "Максимум единственный (строка " << maxRow + 1 << "). Выполняем замену...\n";
        for (int r = maxRow + 1; r < M.nRow; r++) {
            for (int c = 0; c < M.nCol; c++) {
                if (M.nMatrix[r][c] < 0) {
                    M.nMatrix[r][c] = M.nMatrix[r][c] * M.nMatrix[r][c];
                }
            }
        }
    }
 
    M.OutputMatrixGraf("Результирующая матрица", x2, y2);
    cout << "\nНажмите любую клавишу для возврата в меню...";
    _getch();
}
 
//info
void info(){
    clearScreen();
            setColor(LIGHT_CYAN, BLACK);
            cout << "Информация о программисте:\n\n";
            setColor(LIGHT_WHITE, BLACK);
            cout << "Выполнил: Меркушин Дмитрий Алексеевич\n";
            cout << "Группа: 1бИТСн3\n";
            cout << "Вариант: 7\n";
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
            info();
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
