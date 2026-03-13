#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>
#include <sstream>

using namespace std;

// Чтение матрицы из файла
vector<vector<double>> readMatrix(const string& filename, int& n) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла: " << filename << endl;
        exit(1);
    }
    
    file >> n;
    vector<vector<double>> matrix(n, vector<double>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            file >> matrix[i][j];
        }
    }
    file.close();
    return matrix;
}

// Запись матрицы в файл
void writeMatrix(const string& filename, const vector<vector<double>>& matrix) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи: " << filename << endl;
        exit(1);
    }
    
    int n = matrix.size();
    file << n << endl;
    file << fixed << setprecision(6);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            file << matrix[i][j] << " ";
        }
        file << endl;
    }
    file.close();
}

// Последовательное умножение матриц (O(n^3))
vector<vector<double>> multiplyMatrices(const vector<vector<double>>& A, 
                                        const vector<vector<double>>& B) {
    int n = A.size();
    vector<vector<double>> C(n, vector<double>(n, 0.0));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    return C;
}

// Структура результата
struct ExperimentResult {
    int size;
    double time_ms;
    long long operations;
};

// Обработка одной пары матриц
ExperimentResult processPair(int size) {
    ExperimentResult result;
    result.size = size;
    result.operations = (long long)size * size * size;

    stringstream ssA, ssB;
    ssA << "data/matrixA_" << size << ".txt";
    ssB << "data/matrixB_" << size << ".txt";

    int n, m;
    vector<vector<double>> A = readMatrix(ssA.str(), n);
    vector<vector<double>> B = readMatrix(ssB.str(), m);

    if (n != m) {
        cerr << "Ошибка: матрицы должны быть одинакового размера!" << endl;
        exit(1);
    }

    // Умножение с замером времени
    auto start = chrono::high_resolution_clock::now();

    vector<vector<double>> C = multiplyMatrices(A, B);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = end - start;

    result.time_ms = elapsed.count();

    // Запись результата
    stringstream ssR;
    ssR << "data/result_" << size << ".txt";
    writeMatrix(ssR.str(), C);

    return result;
}

int main() {
    // Размеры матриц для обработки
    vector<int> sizes = {200, 400, 800, 1200, 1600, 2000};

    cout << "============================================================" << endl;
    cout << "  LABORATORNAYA RABOTA #1" << endl;
    cout << "  Matrix Multiplication (Sequential)" << endl;
    cout << "============================================================" << endl << endl;

    vector<ExperimentResult> results;

    // Обработка всех размеров
    for (int size : sizes) {
        cout << "Processing " << size << "x" << size << "... ";
        cout.flush();

        ExperimentResult res = processPair(size);
        results.push_back(res);

        cout << fixed << setprecision(3) << res.time_ms << " ms" << endl;
    }

    // Вывод итоговой таблицы
    cout << endl;
    cout << "============================================================" << endl;
    cout << "  EXPERIMENT RESULTS" << endl;
    cout << "============================================================" << endl;
    cout << endl;
    cout << "+------------+----------------+---------------------+" << endl;
    cout << "| Size (n)   | Time (ms)      | Operations (n^3)    |" << endl;
    cout << "+------------+----------------+---------------------+" << endl;

    for (const auto& res : results) {
        cout << "| " << setw(10) << res.size 
             << " | " << setw(14) << fixed << setprecision(3) << res.time_ms
             << " | " << setw(19) << res.operations << " |" << endl;
    }

    cout << "+------------+----------------+---------------------+" << endl;
    cout << endl;

    // Вывод данных для таблицы (CSV формат)
    cout << "Data for table (CSV):" << endl;
    cout << "Size,Time_ms,Operations" << endl;
    for (const auto& res : results) {
        cout << res.size << "," << fixed << setprecision(3) << res.time_ms << "," << res.operations << endl;
    }

    cout << endl;
    cout << "Files saved to data/ folder:" << endl;
    cout << "  - matrixA_<size>.txt, matrixB_<size>.txt - input matrices" << endl;
    cout << "  - result_<size>.txt - multiplication results" << endl;
    cout << endl;
    cout << "For verification run: python verify.py" << endl;

    return 0;
}
