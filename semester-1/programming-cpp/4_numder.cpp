void task_4() {
    system("cls");
    cout << "Задание 4 (Вариант 7): Заменить отрицательные элементы в строках,\n"
         << "расположенных после строки с единственным максимальным элементом, их квадратами.\n\n";

    MATRIX M;
    int x1 = 30,  y1 = 150;
    int x2 = 420, y2 = 150;

    if (M.InputMatrFromKb(x1, y1) == 0) {
        cout << "\nВвод прерван пользователем.\n";
        return;
    }

    // Сохраняем копию исходной матрицы, чтобы нарисовать её в самом конце без затирания
    MATRIX M_orig = M;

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

    // Ставим курсор на 21-ю строку (чтобы окно не прокручивалось вниз)
    SetCursorPosition(21, 0);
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

    cout << "Нажмите любую клавишу для возврата в меню...";

    // Даём консоли 50 мс дорисовать текст, а затем рисуем обе таблицы поверх
    Sleep(50);
    M_orig.OutputMatrixGraf("Исходная матрица", x1, y1);
    M.OutputMatrixGraf("Результирующая матрица", x2, y2);

    _getch();
}
