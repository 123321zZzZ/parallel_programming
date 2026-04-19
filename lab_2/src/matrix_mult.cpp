#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>
#include <sstream>
#include <omp.h>

using namespace std;

vector<vector<double>> readMatrix(const string& filename, int& n) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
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

void writeMatrix(const string& filename, const vector<vector<double>>& matrix) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening output file: " << filename << endl;
        exit(1);
    }

    int n = static_cast<int>(matrix.size());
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

vector<vector<double>> multiplyMatrices(const vector<vector<double>>& A,
                                        const vector<vector<double>>& B,
                                        int threadCount) {
    int n = static_cast<int>(A.size());
    vector<vector<double>> C(n, vector<double>(n, 0.0));

    omp_set_num_threads(threadCount);

#pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return C;
}

struct ExperimentResult {
    int size;
    int threads;
    double time_ms;
    long long operations;
};

ExperimentResult processPair(int size, int threadCount) {
    ExperimentResult result;
    result.size = size;
    result.threads = threadCount;
    result.operations = (long long)size * size * size;

    stringstream ssA, ssB;
    ssA << "data/matrixA_" << size << ".txt";
    ssB << "data/matrixB_" << size << ".txt";

    int n, m;
    vector<vector<double>> A = readMatrix(ssA.str(), n);
    vector<vector<double>> B = readMatrix(ssB.str(), m);

    if (n != m) {
        cerr << "Error: matrices must have the same size!" << endl;
        exit(1);
    }

    auto start = chrono::high_resolution_clock::now();

    vector<vector<double>> C = multiplyMatrices(A, B, threadCount);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = end - start;

    result.time_ms = elapsed.count();

    stringstream ssR;
    ssR << "data/result_" << size << ".txt";
    writeMatrix(ssR.str(), C);

    return result;
}

int main() {
    vector<int> sizes = {200, 400, 800, 1200, 1600, 2000};
    vector<int> threadCounts = {1, 2, 4, 8};
    int maxThreads = omp_get_max_threads();

    cout << "============================================================" << endl;
    cout << "  LABORATORNAYA RABOTA #2" << endl;
    cout << "  Matrix Multiplication (OpenMP)" << endl;
    cout << "============================================================" << endl << endl;
    cout << "OpenMP max threads: " << maxThreads << endl;
    cout << "Processors: " << omp_get_num_procs() << endl << endl;

    vector<ExperimentResult> results;

    for (int size : sizes) {
        for (int threads : threadCounts) {
            if (threads > maxThreads) {
                continue;
            }

            cout << "Processing " << size << "x" << size
                 << " with " << threads << " threads... ";
            cout.flush();

            ExperimentResult res = processPair(size, threads);
            results.push_back(res);

            cout << fixed << setprecision(3) << res.time_ms << " ms" << endl;
        }
    }

    cout << endl;
    cout << "============================================================" << endl;
    cout << "  EXPERIMENT RESULTS" << endl;
    cout << "============================================================" << endl;
    cout << endl;
    cout << "+------------+----------+----------------+---------------------+" << endl;
    cout << "| Size (n)   | Threads  | Time (ms)      | Operations (n^3)    |" << endl;
    cout << "+------------+----------+----------------+---------------------+" << endl;

    for (const auto& res : results) {
        cout << "| " << setw(10) << res.size
             << " | " << setw(8) << res.threads
             << " | " << setw(14) << fixed << setprecision(3) << res.time_ms
             << " | " << setw(19) << res.operations << " |" << endl;
    }

    cout << "+------------+----------+----------------+---------------------+" << endl;
    cout << endl;

    cout << "Data for table (CSV):" << endl;
    cout << "Size,Threads,Time_ms,Operations" << endl;
    for (const auto& res : results) {
        cout << res.size << ","
             << res.threads << ","
             << fixed << setprecision(3) << res.time_ms << ","
             << res.operations << endl;
    }

    ofstream csv("data/results.csv");
    if (csv.is_open()) {
        csv << "Size,Threads,Time_ms,Operations" << endl;
        for (const auto& res : results) {
            csv << res.size << ","
                << res.threads << ","
                << fixed << setprecision(3) << res.time_ms << ","
                << res.operations << endl;
        }
        csv.close();
        cout << endl << "CSV saved to data/results.csv" << endl;
    }

    cout << endl;
    cout << "Files saved to data/ folder:" << endl;
    cout << "  - matrixA_<size>.txt, matrixB_<size>.txt - input matrices" << endl;
    cout << "  - result_<size>.txt - multiplication results" << endl;
    cout << endl;
    cout << "For verification run: python verify.py" << endl;

    return 0;
}
