#define MROW 5
#define MCOL 5
#define PAUSE _getch()
#define ClearCin cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n')

// Вспомогательные функции работы с курсором из лекции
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

// Структура матрицы со слайдов
typedef struct _MATRIX {
    double nMatrix[MROW][MCOL]{};
    int nRow{}, nCol{};

    int InputMatrFromKb(int pindx, int pindy);
    void OutputMatrixGraf(string pstitle, int pindx, int pindy);
} MATRIX;

// Ввод матрицы с клавиатуры (со слайдов 6–7)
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

// Графический вывод матрицы в консоль через Windows GDI (со слайдов 2–5)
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

    // Сетка таблицы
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

    // Заголовки столбцов C1..C5
    SetTextColor(hdc, RGB(0, 255, 255));
    for (int j = 0; j < MCOL; j++) {
        int nx = indentX + (j + 1) * cellW;
        sprintf_s(txt, "C%d", j + 1);
        GetTextExtentPoint32A(hdc, txt, (int)strlen(txt), &sz);
        TextOutA(hdc, nx + (cellW - sz.cx) / 2, ny + (cellH - sz.cy) / 2, txt, (int)strlen(txt));
    }

    // Заголовки строк R1..R5 и значения элементов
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

// Задание 4 (Вариант 7)
int task_4() {
    cout << "Лабораторная работа. Вариант 7. Задание 4\n";
    cout << "Замена отрицательных элементов в строках после максимума их квадратами.\n\n";

    MATRIX matr, newmatr;

    if (matr.InputMatrFromKb(200, 140) < 0) {
        cout << "\nОшибка ввода данных матрицы. Расчет задания прерван!\n";
        return -1;
    }

    // Поиск максимального элемента и его позиции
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

    // Формируем новую матрицу по условию варианта 7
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

    // Рисуем вторую таблицу ниже первой
    newmatr.OutputMatrixGraf("Новая матрица", 200, 380);

    // Опускаем курсор ниже таблиц, чтобы сообщение waitForKey() не залезло на рисунок
    SetCursorPosition(26, 0);
    return 0;
}
