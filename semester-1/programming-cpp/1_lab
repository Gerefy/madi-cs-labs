#include <iostream>
#include <cmath>

#define ClearCin cin.clear(); cin.ignore(32767, '\n')
#define PAUSE system("pause")
#define MROW 20
#define MCOL 20

using namespace std;

// Функция для ввода
double chislo(const char* var_name) {
    double val;
    cout << "Введите " << var_name << " = ";
    while (!(cin >> val)) {
        cout << "Ошибка ввода! Напишите число.\n";
        cout << "Повторите ввод " << var_name << " = ";
        ClearCin;
    }
    return val;
}

int celoe_chislo(const char* text) {
    int val;
    cout << text;
    while (!(cin >> val)) {
        cout << "Ошибка ввода! Введите целое число: ";
        ClearCin;
    }
    return val;
}

// 2.1

bool kuda(double a, double d) {
    return (d < a && a < 15.3);
}

void pervi(double a, double b, double d, double& p1, double& p2, double& x, double& y, int& k) {
    p1 = 2 * pow(a, 2);
    p2 = 3 * pow(b, 3);
    x = p1 - p2;
    y = a - d;
    k = 1;
}

bool vtoroi(double a, double b, double d, double& pod_kornem, double& val, double& x, double& y, int& k) {
    pod_kornem = a - b;
    if (pod_kornem < 0) {
        return false;
    }
    val = sqrt(pod_kornem);
    x = val + d;
    y = 10.5 * b;
    k = 2;
    return true;
}

void task_2_1() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 2.1\n";
    cout << "Условие задачи:\n";
    cout << "Даны переменные a, b, d. Определить:\n";
    cout << "Если d < a < 15.3, то x = 2*a^2 - 3*b^3, y = a - d, k = 1\n";
    cout << "В др. случаях: x = sqrt(a - b) + d, y = 10.5 * b, k = 2\n\n";

    double a = chislo("a");
    double b = chislo("b");
    double d = chislo("d");

    cout << "\nВведенные данные: a = " << a << ", b = " << b << ", d = " << d << "\n\n";

    double x = 0, y = 0;
    int k = 0;

    cout << "1) Проверяем условие " << d << " < " << a << " < 15.3\n";

    if (kuda(a, d)) {
        cout << "- Условие истинно. Считаем по 1 ветке:\n";
        double p1 = 0, p2 = 0;
        pervi(a, b, d, p1, p2, x, y, k);

        cout << "2) Промежуточный расчет 2 * a^2 = " << p1 << "\n";
        cout << "3) Промежуточный расчет 3 * b^3 = " << p2 << "\n";
        cout << "4) Вычисляем x = " << p1 << " - " << p2 << " = " << x << "\n";
        cout << "5) Вычисляем y = " << a << " - " << d << " = " << y << "\n";
    }
    else {
        cout << "- Условие ложно. Считаем по 2 ветке:\n";
        double pod_kornem = 0, val = 0;
        bool ok = vtoroi(a, b, d, pod_kornem, val, x, y, k);

        cout << "2) Подкоренное выражение a - b = " << pod_kornem << "\n";

        if (!ok) {
            cout << "Ошибка: подкоренное выражение меньше 0, корень не извлекается!\n\n";
            return;
        }

        cout << "3) Корень sqrt(" << pod_kornem << ") = " << val << "\n";
        cout << "4) Вычисляем x = " << val << " + " << d << " = " << x << "\n";
        cout << "5) Вычисляем y = 10.5 * " << b << " = " << y << "\n";
    }

    cout << "\nИтоговый ответ:\n";
    cout << "x = " << x << endl;
    cout << "y = " << y << endl;
    cout << "k = " << k << endl << endl;
}

// 2.2

bool proverka_gp(double x1, double x2, double x3, double& kv_x2, double& pr_x1_x3, double& diff, double& q) {
    kv_x2 = x2 * x2;
    pr_x1_x3 = x1 * x3;
    diff = fabs(kv_x2 - pr_x1_x3);

    if (x1 != 0 && x2 != 0 && x3 != 0 && diff < 1e-9) {
        q = x2 / x1;
        return true;
    }

    q = 0;
    return false;
}

void task_2_2() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 2.2\n";
    cout << "Условие задачи:\n";
    cout << "Даны переменные x1, x2, x3. Определить, являются ли они\n";
    cout << "последовательными членами геометрической прогрессии, и найти знаменатель.\n\n";

    double x1 = chislo("x1");
    double x2 = chislo("x2");
    double x3 = chislo("x3");

    cout << "\nВведенные данные: x1 = " << x1 << ", x2 = " << x2 << ", x3 = " << x3 << "\n\n";

    double kv_x2 = 0, pr_x1_x3 = 0, diff = 0, q = 0;
    bool ok = proverka_gp(x1, x2, x3, kv_x2, pr_x1_x3, diff, q);

    cout << "1) Проверка на ноль: x1 = " << x1 << ", x2 = " << x2 << ", x3 = " << x3 << "\n";
    cout << "2) Квадрат среднего члена x2^2 = " << kv_x2 << "\n";
    cout << "3) Произведение крайних членов x1 * x3 = " << pr_x1_x3 << "\n";
    cout << "4) Разность |x2^2 - x1*x3| = " << diff << "\n";

    cout << "\nИтоговый ответ:\n";
    if (ok) {
        cout << "Числа являются последовательными членами геометрической прогрессии.\n";
        cout << "Знаменатель прогрессии q = " << q << "\n\n";
    }
    else {
        cout << "Числа НЕ являются членами геометрической прогрессии.\n\n";
    }
}

// 3.2

double summa_massiva(double arr[], int size) {
    double s = 0;
    for (int i = 0; i < size; i++) {
        s += arr[i];
    }
    return s;
}

bool raschet_3_2(double f[], double l[], double d[], double& sum_f, double& sum_l, double& S1, double& sr_f, double& sr_l, double& Sfl, int& min_idx, int& max_idx) {
    sum_f = summa_massiva(f, 14);
    sum_l = summa_massiva(l, 7);

    if (l[0] == 0) {
        return false;
    }

    S1 = (sum_f - sum_l) / l[0];

    if (S1 == 0) {
        return false;
    }

    for (int j = 0; j < 7; j++) {
        d[j] = l[j] / S1;
    }

    sr_f = sum_f / 14.0;
    sr_l = sum_l / 7.0;
    Sfl = fabs(sr_f - sr_l);

    min_idx = 0;
    max_idx = 0;
    for (int j = 1; j < 7; j++) {
        if (d[j] < d[min_idx]) min_idx = j;
        if (d[j] > d[max_idx]) max_idx = j;
    }

    return true;
}

void task_3_2() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 3.2\n";
    cout << "Условие задачи:\n";
    cout << "Даны массивы f[14] и l[7]. Вычислить S1 = (sum(f) - sum(l)) / l1.\n";
    cout << "Построить массив d[j] = l[j] / S1. Найти Sfl = |sr_f - sr_l|.\n";
    cout << "Максимум массива d уменьшить на Sfl, минимум увеличить на Sfl.\n\n";

    double f[14], l[7], d[7];

    cout << "Введите 14 элементов массива f:\n";
    for (int i = 0; i < 14; i++) {
        cout << "f[" << i + 1 << "] = ";
        while (!(cin >> f[i])) {
            cout << "Ошибка ввода! Повторите f[" << i + 1 << "] = ";
            ClearCin;
        }
    }

    cout << "\nВведите 7 элементов массива l:\n";
    for (int j = 0; j < 7; j++) {
        cout << "l[" << j + 1 << "] = ";
        while (!(cin >> l[j])) {
            cout << "Ошибка ввода! Повторите l[" << j + 1 << "] = ";
            ClearCin;
        }
    }

    double sum_f = 0, sum_l = 0, S1 = 0, sr_f = 0, sr_l = 0, Sfl = 0;
    int min_idx = 0, max_idx = 0;

    if (!raschet_3_2(f, l, d, sum_f, sum_l, S1, sr_f, sr_l, Sfl, min_idx, max_idx)) {
        cout << "\nОшибка: деление на ноль (l1 = 0 или S1 = 0)!\n\n";
        return;
    }

    cout << "\nПромежуточные результаты\n";
    cout << "1) Сумма элементов массива f = " << sum_f << "\n";
    cout << "2) Сумма элементов массива l = " << sum_l << "\n";
    cout << "3) S1 = " << S1 << "\n";
    cout << "4) Полученный массив d до изменения: ";
    for (int j = 0; j < 7; j++) {
        cout << d[j] << "  ";
    }
    cout << "\n";
    cout << "5) Среднее арифметическое f = " << sr_f << ", среднее l = " << sr_l << "\n";
    cout << "6) Sfl = " << Sfl << "\n";
    cout << "7) Макс. элемент d[" << max_idx + 1 << "] = " << d[max_idx] << ", мин. элемент d[" << min_idx + 1 << "] = " << d[min_idx] << "\n";

    d[max_idx] -= Sfl;
    d[min_idx] += Sfl;

    cout << "\nИтоговый измененный массив d:\n";
    for (int j = 0; j < 7; j++) {
        cout << d[j] << "  ";
    }
    cout << "\n\n";
}

// 4

typedef struct _MATRIX {
    double nMatrix[MROW][MCOL]{};
    int nRow{}, nCol{};

    void InputMatr() {
        cout << "Введите элементы матрицы:\n";
        for (int r = 0; r < nRow; r++) {
            for (int c = 0; c < nCol; c++) {
                cout << "Matr[" << r + 1 << "][" << c + 1 << "] = ";
                while (!(cin >> nMatrix[r][c])) {
                    cout << "Ошибка ввода! Повторите Matr[" << r + 1 << "][" << c + 1 << "] = ";
                    ClearCin;
                }
            }
        }
    }

    void OutputMatr() {
        for (int r = 0; r < nRow; r++) {
            for (int c = 0; c < nCol; c++) {
                cout << nMatrix[r][c] << "\t";
            }
            cout << "\n";
        }
    }

    double FindMax(int& max_r, int& max_c) {
        double max_val = nMatrix[0][0];
        max_r = 0;
        max_c = 0;
        for (int r = 0; r < nRow; r++) {
            for (int c = 0; c < nCol; c++) {
                if (nMatrix[r][c] > max_val) {
                    max_val = nMatrix[r][c];
                    max_r = r;
                    max_c = c;
                }
            }
        }
        return max_val;
    }

    int ReplaceNegativesAfterRow(int max_r) {
        int count = 0;
        for (int r = max_r + 1; r < nRow; r++) {
            for (int c = 0; c < nCol; c++) {
                if (nMatrix[r][c] < 0) {
                    nMatrix[r][c] = nMatrix[r][c] * nMatrix[r][c];
                    count++;
                }
            }
        }
        return count;
    }
} MATRIX;

void task_4() {
    cout << "\nЛабораторная работа. Вариант 7. Задание 4\n";
    cout << "Условие задачи:\n";
    cout << "В матрице имеется единственный максимальный элемент.\n";
    cout << "Все отрицательные элементы в строках, которые следуют за строкой,\n";
    cout << "содержащей максимум, заменить их квадратами.\n\n";

    MATRIX matr;

    matr.nRow = celoe_chislo("Введите количество строк (от 1 до 20): ");
    while (matr.nRow <= 0 || matr.nRow > MROW) {
        matr.nRow = celoe_chislo("Ошибка! Введите от 1 до 20: ");
    }

    matr.nCol = celoe_chislo("Введите количество столбцов (от 1 до 20): ");
    while (matr.nCol <= 0 || matr.nCol > MCOL) {
        matr.nCol = celoe_chislo("Ошибка! Введите от 1 до 20: ");
    }

    matr.InputMatr();

    cout << "\nИсходная матрица:\n";
    matr.OutputMatr();

    int max_r = 0, max_c = 0;
    double max_val = matr.FindMax(max_r, max_c);

    cout << "\nПромежуточные результаты\n";
    cout << "1) Максимальный элемент матрицы = " << max_val << "\n";
    cout << "2) Находится в строке " << max_r + 1 << ", столбце " << max_c + 1 << "\n";

    if (max_r == matr.nRow - 1) {
        cout << "3) Максимум в последней строке, строк после него нет.\n";
    }
    else {
        int replaced = matr.ReplaceNegativesAfterRow(max_r);
        cout << "3) Обработаны строки с " << max_r + 2 << " по " << matr.nRow << "\n";
        cout << "4) Заменено отрицательных элементов: " << replaced << "\n";
    }

    cout << "\nИтоговая матрица:\n";
    matr.OutputMatr();
    cout << "\n";
}


int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Фамилия Имя, Группа\n";
    cout << "Вариант 7\n\n";

    while (true) {
        cout << "Меню:\n";
        cout << "1 - Задача 2.1\n";
        cout << "2 - Задача 2.2\n";
        cout << "3 - Задача 3.2\n";
        cout << "4 - Задача 4 (Матрица)\n";
        cout << "0 - Выход\n";

        int choice = celoe_chislo("Выберите пункт: ");

        switch (choice) {
        case 1:
            task_2_1();
            break;
        case 2:
            task_2_2();
            break;
        case 3:
            task_3_2();
            break;
        case 4:
            task_4();
            break;
        case 0:
            PAUSE;
            return 0;
        default:
            cout << "Неверный пункт меню!\n\n";
            break;
        }
    }
}
