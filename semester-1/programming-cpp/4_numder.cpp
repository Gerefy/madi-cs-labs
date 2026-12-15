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
    HWND hwnd = GetConsoleWindow();
    HDC hdc = GetDC(hwnd);

    int cellW = 70; // ширина ячейки
    int cellH = 30; // высота ячейки

    // Очистка области под таблицу с запасом
    HBRUSH hBrush = CreateSolidBrush(RGB(12, 12, 12));
    RECT rect = { pindx - 5, pindy - 25, pindx + MCOL * cellW + 20, pindy + MROW * cellH + 20 };
    FillRect(hdc, &rect, hBrush);
    DeleteObject(hBrush);

    SetTextColor(hdc, RGB(255, 255, 255));
    SetBkMode(hdc, TRANSPARENT);
    TextOutA(hdc, pindx, pindy - 20, pstitle.c_str(), (int)pstitle.length());

    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
    SelectObject(hdc, hPen);

    // Рисуем горизонтальные линии (по nRow)
    for (int r = 0; r <= nRow; r++) {
        MoveToEx(hdc, pindx, pindy + r * cellH, NULL);
        LineTo(hdc, pindx + nCol * cellW, pindy + r * cellH);
    }

    // Рисуем вертикальные линии (по nCol)
    for (int c = 0; c <= nCol; c++) {
        MoveToEx(hdc, pindx + c * cellW, pindy, NULL);
        LineTo(hdc, pindx + c * cellW, pindy + nRow * cellH);
    }

    // Выводим числа в ячейки (до nRow и nCol)
    char buf[32];
    for (int r = 0; r < nRow; r++) {
        for (int c = 0; c < nCol; c++) {
            sprintf_s(buf, "%.2f", nMatrix[r][c]);
            TextOutA(hdc, pindx + c * cellW + 8, pindy + r * cellH + 7, buf, (int)strlen(buf));
        }
    }

    DeleteObject(hPen);
    ReleaseDC(hwnd, hdc);
}

void task_4() {
    system("cls");
    cout << "Задание 4 (Вариант 7): Заменить отрицательные элементы в строках,\n"
         << "расположенных после строки с единственным максимальным элементом, их квадратами.\n\n";

    MATRIX M;
    // Координаты для отрисовки таблиц (подбери при необходимости под размер окна)
    int x1 = 450, y1 = 100;
    int x2 = 450, y2 = 350;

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

    cout << "\nМаксимальный элемент: " << maxVal << " (встречается раз: " << countMax << ")\n";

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
