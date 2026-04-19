#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>
#include <sstream>
#include <numeric>
#include <mpi.h>

using namespace std;

vector<vector<double>> readMatrix(const string& filename, int& n) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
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
        MPI_Abort(MPI_COMM_WORLD, 1);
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

vector<double> flattenMatrix(const vector<vector<double>>& matrix) {
    int n = static_cast<int>(matrix.size());
    vector<double> result(n * n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            result[i * n + j] = matrix[i][j];
        }
    }

    return result;
}

vector<vector<double>> restoreMatrix(const vector<double>& data, int n) {
    vector<vector<double>> matrix(n, vector<double>(n));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            matrix[i][j] = data[i * n + j];
        }
    }

    return matrix;
}

void buildCounts(int n, int processes, vector<int>& counts, vector<int>& displs) {
    counts.assign(processes, 0);
    displs.assign(processes, 0);

    int baseRows = n / processes;
    int extraRows = n % processes;
    int offset = 0;

    for (int rank = 0; rank < processes; ++rank) {
        int rows = baseRows + (rank < extraRows ? 1 : 0);
        counts[rank] = rows * n;
        displs[rank] = offset;
        offset += counts[rank];
    }
}

void multiplyLocal(const vector<double>& localA,
                   const vector<double>& B,
                   vector<double>& localC,
                   int localRows,
                   int n) {
    for (int i = 0; i < localRows; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                localC[i * n + j] += localA[i * n + k] * B[k * n + j];
            }
        }
    }
}

struct ExperimentResult {
    int size;
    int processes;
    double time_ms;
    long long operations;
};

ExperimentResult processPair(int size, int rank, int processes) {
    ExperimentResult result;
    result.size = size;
    result.processes = processes;
    result.operations = static_cast<long long>(size) * size * size;

    int n = size;
    vector<double> AFlat;
    vector<double> BFlat;

    if (rank == 0) {
        stringstream ssA, ssB;
        ssA << "data/matrixA_" << size << ".txt";
        ssB << "data/matrixB_" << size << ".txt";

        int m;
        vector<vector<double>> A = readMatrix(ssA.str(), n);
        vector<vector<double>> B = readMatrix(ssB.str(), m);

        if (n != m) {
            cerr << "Error: matrices must have the same size!" << endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        AFlat = flattenMatrix(A);
        BFlat = flattenMatrix(B);
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    BFlat.resize(n * n);
    MPI_Bcast(BFlat.data(), n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    vector<int> counts, displs;
    buildCounts(n, processes, counts, displs);

    int localCount = counts[rank];
    int localRows = localCount / n;
    vector<double> localA(localCount);
    vector<double> localC(localCount, 0.0);

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    MPI_Scatterv(AFlat.data(), counts.data(), displs.data(), MPI_DOUBLE,
                 localA.data(), localCount, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    multiplyLocal(localA, BFlat, localC, localRows, n);

    vector<double> CFlat;
    if (rank == 0) {
        CFlat.resize(n * n);
    }

    MPI_Gatherv(localC.data(), localCount, MPI_DOUBLE,
                CFlat.data(), counts.data(), displs.data(), MPI_DOUBLE,
                0, MPI_COMM_WORLD);

    MPI_Barrier(MPI_COMM_WORLD);
    double end = MPI_Wtime();

    result.time_ms = (end - start) * 1000.0;

    if (rank == 0) {
        stringstream ssR;
        ssR << "data/result_" << size << ".txt";
        writeMatrix(ssR.str(), restoreMatrix(CFlat, n));
    }

    return result;
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, processes;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &processes);

    vector<int> sizes = {200, 400, 800, 1200, 1600, 2000};
    vector<ExperimentResult> results;

    if (rank == 0) {
        cout << "============================================================" << endl;
        cout << "  LABORATORNAYA RABOTA #3" << endl;
        cout << "  Matrix Multiplication (MPI)" << endl;
        cout << "============================================================" << endl << endl;
        cout << "MPI processes: " << processes << endl << endl;
    }

    for (int size : sizes) {
        if (rank == 0) {
            cout << "Processing " << size << "x" << size
                 << " with " << processes << " processes... ";
            cout.flush();
        }

        ExperimentResult res = processPair(size, rank, processes);

        if (rank == 0) {
            results.push_back(res);
            cout << fixed << setprecision(3) << res.time_ms << " ms" << endl;
        }
    }

    if (rank == 0) {
        cout << endl;
        cout << "============================================================" << endl;
        cout << "  EXPERIMENT RESULTS" << endl;
        cout << "============================================================" << endl;
        cout << endl;
        cout << "+------------+-----------+----------------+---------------------+" << endl;
        cout << "| Size (n)   | Processes | Time (ms)      | Operations (n^3)    |" << endl;
        cout << "+------------+-----------+----------------+---------------------+" << endl;

        for (const auto& res : results) {
            cout << "| " << setw(10) << res.size
                 << " | " << setw(9) << res.processes
                 << " | " << setw(14) << fixed << setprecision(3) << res.time_ms
                 << " | " << setw(19) << res.operations << " |" << endl;
        }

        cout << "+------------+-----------+----------------+---------------------+" << endl;
        cout << endl;

        cout << "Data for table (CSV):" << endl;
        cout << "Size,Processes,Time_ms,Operations" << endl;
        for (const auto& res : results) {
            cout << res.size << ","
                 << res.processes << ","
                 << fixed << setprecision(3) << res.time_ms << ","
                 << res.operations << endl;
        }

        ofstream csv("data/results.csv", ios::app);
        if (csv.is_open()) {
            for (const auto& res : results) {
                csv << res.size << ","
                    << res.processes << ","
                    << fixed << setprecision(3) << res.time_ms << ","
                    << res.operations << endl;
            }
            csv.close();
        }

        cout << endl;
        cout << "Files saved to data/ folder:" << endl;
        cout << "  - matrixA_<size>.txt, matrixB_<size>.txt - input matrices" << endl;
        cout << "  - result_<size>.txt - multiplication results" << endl;
        cout << "  - results.csv - experiment table" << endl;
        cout << endl;
        cout << "For verification run: python verify.py" << endl;
    }

    MPI_Finalize();
    return 0;
}
