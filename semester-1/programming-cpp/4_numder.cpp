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

    // Очистка области под максимальный размер таблицы (на случай смены размеров)
    HBRUSH hClear = CreateSolidBrush(RGB(12, 12, 12));
    RECT clearRect = { pindx - 5, pindy - 5, pindx + (MCOL + 1) * cellW + 15, pindy + (MROW + 1) * cellH + 45 };
    FillRect(hdc, &clearRect, hClear);
    DeleteObject(hClear);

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
    int x1 = 30,  y1 = 180;
    int x2 = 420, y2 = 180;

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
