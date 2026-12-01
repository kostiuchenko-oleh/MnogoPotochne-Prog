#include <iostream>
#include <vector>
#include <thread>
#include <future>
#include <stdexcept>

using Matrix = std::vector<std::vector<int>>;

void generateMatrices(int N, std::promise<std::pair<Matrix, Matrix>> promise) {
    try {
        Matrix A(N, std::vector<int>(N));
        Matrix B(N, std::vector<int>(N));


        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                A[i][j] = i + j + 1;
                B[i][j] = (i + 1) * (j + 1);
            }
        }


        promise.set_value({ A, B });
    }
    catch (...) {

        promise.set_exception(std::current_exception());
    }
}

Matrix multiplyRows(const Matrix& A, const Matrix& B, size_t startRow, size_t endRow) {
    size_t N = A.size();
    Matrix part(endRow - startRow, std::vector<int>(N, 0));

    for (size_t i = startRow; i < endRow; ++i) {
        for (size_t j = 0; j < N; ++j) {
            for (size_t k = 0; k < N; ++k) {
                part[i - startRow][j] += A[i][k] * B[k][j];
            }
        }
    }
    return part;
}

int main() {
    int N;
    std::cout << "Enter matrix size N: ";
    std::cin >> N;

    std::promise<std::pair<Matrix, Matrix>> promise;
    std::future<std::pair<Matrix, Matrix>> future = promise.get_future();

    std::thread generator(generateMatrices, N, std::move(promise));

    Matrix A, B;
    try {

        auto matrices = future.get();
        A = matrices.first;
        B = matrices.second;
        std::cout << "Matrices generated successfully.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        generator.join();
        return 1;
    }

    generator.join();

    unsigned int numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 2;

    if (numThreads > static_cast<unsigned int>(N)) {
        numThreads = static_cast<unsigned int>(N);
    }

    std::vector<std::future<Matrix>> futures;
    size_t rowsPerThread = static_cast<size_t>(N) / numThreads;
    size_t remainder = static_cast<size_t>(N) % numThreads;

    size_t start = 0;
    for (unsigned int t = 0; t < numThreads; ++t) {
        size_t end = start + rowsPerThread + (t < remainder ? 1 : 0);

        futures.push_back(std::async(std::launch::async,
            multiplyRows,
            std::cref(A), std::cref(B),
            start, end));
        start = end;
    }

    Matrix C(N, std::vector<int>(N));

    start = 0;
    for (unsigned int t = 0; t < numThreads; ++t) {
        Matrix part = futures[t].get();

        size_t rowsInPart = part.size();
        for (size_t i = 0; i < rowsInPart; ++i) {
            C[start + i] = part[i];
        }
        start += rowsInPart;
    }


    std::cout << "\nMatrix A:\n";
    for (const auto& row : A) {
        for (int val : row) std::cout << val << "\t";
        std::cout << "\n";
    }

    std::cout << "\nMatrix B:\n";
    for (const auto& row : B) {
        for (int val : row) std::cout << val << "\t";
        std::cout << "\n";
    }

    std::cout << "\nResult C = A x B:\n";
    for (const auto& row : C) {
        for (int val : row) std::cout << val << "\t";
        std::cout << "\n";
    }

    return 0;
}
