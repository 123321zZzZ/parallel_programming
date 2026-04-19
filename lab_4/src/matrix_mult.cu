#include <cuda_runtime.h>

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

#define CUDA_CHECK(call)                                                      \
    do {                                                                      \
        cudaError_t error = (call);                                           \
        if (error != cudaSuccess) {                                           \
            cerr << "CUDA error: " << cudaGetErrorString(error)               \
                 << " (" << __FILE__ << ":" << __LINE__ << ")" << endl;     \
            exit(1);                                                          \
        }                                                                     \
    } while (0)

struct Matrix {
    int n;
    vector<double> values;
};

struct BlockConfig {
    int x;
    int y;
};

struct ExperimentResult {
    int size;
    int block_x;
    int block_y;
    int grid_x;
    int grid_y;
    double time_ms;
    long long operations;
};

__global__ void multiplyKernel(const double* A, const double* B, double* C, int n) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row < n && col < n) {
        double sum = 0.0;
        for (int k = 0; k < n; ++k) {
            sum += A[row * n + k] * B[k * n + col];
        }
        C[row * n + col] = sum;
    }
}

Matrix readMatrix(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }

    Matrix matrix;
    file >> matrix.n;
    matrix.values.resize(static_cast<size_t>(matrix.n) * matrix.n);

    for (int i = 0; i < matrix.n; ++i) {
        for (int j = 0; j < matrix.n; ++j) {
            file >> matrix.values[static_cast<size_t>(i) * matrix.n + j];
        }
    }

    file.close();
    return matrix;
}

void writeMatrix(const string& filename, const Matrix& matrix) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening output file: " << filename << endl;
        exit(1);
    }

    file << matrix.n << endl;
    file << fixed << setprecision(6);
    for (int i = 0; i < matrix.n; ++i) {
        for (int j = 0; j < matrix.n; ++j) {
            file << matrix.values[static_cast<size_t>(i) * matrix.n + j] << " ";
        }
        file << endl;
    }

    file.close();
}

ExperimentResult processPair(int size, const BlockConfig& blockConfig) {
    ExperimentResult result;
    result.size = size;
    result.block_x = blockConfig.x;
    result.block_y = blockConfig.y;
    result.grid_x = (size + blockConfig.x - 1) / blockConfig.x;
    result.grid_y = (size + blockConfig.y - 1) / blockConfig.y;
    result.operations = static_cast<long long>(size) * size * size;

    stringstream ssA, ssB;
    ssA << "data/matrixA_" << size << ".txt";
    ssB << "data/matrixB_" << size << ".txt";

    Matrix A = readMatrix(ssA.str());
    Matrix B = readMatrix(ssB.str());

    if (A.n != B.n) {
        cerr << "Error: matrices must have the same size!" << endl;
        exit(1);
    }

    Matrix C;
    C.n = A.n;
    C.values.assign(static_cast<size_t>(C.n) * C.n, 0.0);

    size_t bytes = static_cast<size_t>(C.n) * C.n * sizeof(double);

    double* dA = nullptr;
    double* dB = nullptr;
    double* dC = nullptr;

    CUDA_CHECK(cudaMalloc(&dA, bytes));
    CUDA_CHECK(cudaMalloc(&dB, bytes));
    CUDA_CHECK(cudaMalloc(&dC, bytes));

    CUDA_CHECK(cudaMemcpy(dA, A.values.data(), bytes, cudaMemcpyHostToDevice));
    CUDA_CHECK(cudaMemcpy(dB, B.values.data(), bytes, cudaMemcpyHostToDevice));

    dim3 block(blockConfig.x, blockConfig.y);
    dim3 grid(result.grid_x, result.grid_y);

    cudaEvent_t start, stop;
    CUDA_CHECK(cudaEventCreate(&start));
    CUDA_CHECK(cudaEventCreate(&stop));

    CUDA_CHECK(cudaEventRecord(start));
    multiplyKernel<<<grid, block>>>(dA, dB, dC, C.n);
    CUDA_CHECK(cudaGetLastError());
    CUDA_CHECK(cudaEventRecord(stop));
    CUDA_CHECK(cudaEventSynchronize(stop));

    float elapsed = 0.0f;
    CUDA_CHECK(cudaEventElapsedTime(&elapsed, start, stop));
    result.time_ms = elapsed;

    CUDA_CHECK(cudaMemcpy(C.values.data(), dC, bytes, cudaMemcpyDeviceToHost));

    CUDA_CHECK(cudaEventDestroy(start));
    CUDA_CHECK(cudaEventDestroy(stop));
    CUDA_CHECK(cudaFree(dA));
    CUDA_CHECK(cudaFree(dB));
    CUDA_CHECK(cudaFree(dC));

    stringstream ssR;
    ssR << "data/result_" << size << ".txt";
    writeMatrix(ssR.str(), C);

    return result;
}

int main() {
    vector<int> sizes = {200, 400, 800, 1200, 1600, 2000};
    vector<BlockConfig> blockConfigs = {{8, 8}, {16, 16}, {32, 32}};

    int device = 0;
    cudaDeviceProp props{};
    CUDA_CHECK(cudaGetDevice(&device));
    CUDA_CHECK(cudaGetDeviceProperties(&props, device));

    cout << "============================================================" << endl;
    cout << "  LABORATORNAYA RABOTA #4" << endl;
    cout << "  Matrix Multiplication (CUDA)" << endl;
    cout << "============================================================" << endl << endl;
    cout << "CUDA device: " << props.name << endl << endl;

    vector<ExperimentResult> results;

    for (int size : sizes) {
        for (const auto& blockConfig : blockConfigs) {
            cout << "Processing " << size << "x" << size
                 << " with block " << blockConfig.x << "x" << blockConfig.y << "... ";
            cout.flush();

            ExperimentResult res = processPair(size, blockConfig);
            results.push_back(res);

            cout << fixed << setprecision(3) << res.time_ms << " ms" << endl;
        }
    }

    cout << endl;
    cout << "============================================================" << endl;
    cout << "  EXPERIMENT RESULTS" << endl;
    cout << "============================================================" << endl;
    cout << endl;
    cout << "+------------+-----------+-----------+-----------+-----------+----------------+---------------------+" << endl;
    cout << "| Size (n)   | Block X   | Block Y   | Grid X    | Grid Y    | Time (ms)      | Operations (n^3)    |" << endl;
    cout << "+------------+-----------+-----------+-----------+-----------+----------------+---------------------+" << endl;

    for (const auto& res : results) {
        cout << "| " << setw(10) << res.size
             << " | " << setw(9) << res.block_x
             << " | " << setw(9) << res.block_y
             << " | " << setw(9) << res.grid_x
             << " | " << setw(9) << res.grid_y
             << " | " << setw(14) << fixed << setprecision(3) << res.time_ms
             << " | " << setw(19) << res.operations << " |" << endl;
    }

    cout << "+------------+-----------+-----------+-----------+-----------+----------------+---------------------+" << endl;
    cout << endl;

    cout << "Data for table (CSV):" << endl;
    cout << "Size,BlockX,BlockY,GridX,GridY,Time_ms,Operations" << endl;
    for (const auto& res : results) {
        cout << res.size << ","
             << res.block_x << ","
             << res.block_y << ","
             << res.grid_x << ","
             << res.grid_y << ","
             << fixed << setprecision(3) << res.time_ms << ","
             << res.operations << endl;
    }

    ofstream csv("data/results.csv");
    if (csv.is_open()) {
        csv << "Size,BlockX,BlockY,GridX,GridY,Time_ms,Operations" << endl;
        for (const auto& res : results) {
            csv << res.size << ","
                << res.block_x << ","
                << res.block_y << ","
                << res.grid_x << ","
                << res.grid_y << ","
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

    CUDA_CHECK(cudaDeviceReset());
    return 0;
}
