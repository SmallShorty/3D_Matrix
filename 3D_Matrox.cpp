#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

// Функция поиска координат числа z в трехмерном массиве
vector<vector<int>> findCoordinates(int*** mtrx, int l, int m, int n, int z) {
    vector<vector<int>> results;

    for (int i = 0; i < l; ++i) {
        for (int j = 0; j < m; ++j) {
            for (int k = 0; k < n; ++k) {
                if (mtrx[i][j][k] == z) {
                    results.push_back({ i, j, k });
                }
            }
        }
    }
    return results;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    int l = 3, m = 3, n = 3;
    int z;

    int*** mtrx = new int** [l];
    for (int i = 0; i < l; ++i) {
        mtrx[i] = new int* [m];
        for (int j = 0; j < m; ++j) {
            mtrx[i][j] = new int[n];
        }
    }

    // 2. Заполнение случайными числами от 0 до 9 и вывод матрицы
    cout << "Сгенерированная матрица (слои):\n";
    for (int i = 0; i < l; ++i) {
        cout << "Слой " << i << ":" << endl;
        for (int j = 0; j < m; ++j) {
            for (int k = 0; k < n; ++k) {
                mtrx[i][j][k] = rand() % 10;
                cout << mtrx[i][j][k] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }

    cout << "Введите число для поиска (от 0 до 9): ";
    cin >> z;

    vector<vector<int>> coords = findCoordinates(mtrx, l, m, n, z);

    if (coords.empty()) {
        cout << "Значение " << z << " не найдено." << endl;
    }
    else {
        cout << "Значение " << z
            << " найдено в позициях [слой][строка][столбец]:" << endl;
        for (const auto& pos : coords) {
            cout << "[" << pos[0] << "][" << pos[1] << "][" << pos[2] << "]" << endl;
        }
    }

    // Освобождение памяти
    for (int i = 0; i < l; ++i) {
        for (int j = 0; j < m; ++j) {
            delete[] mtrx[i][j];
        }
        delete[] mtrx[i];
    }
    delete[] mtrx;

    return 0;
}