#include <iostream>
#include <thread> 
#include <vector> 

const int SIZE = 10;

void Fill1D(double* arr, int size)
{
	for (int i = 0; i < size; ++i)
	{
		for (int j = 0; j < size; ++j)
		{
			arr[i * size + j] = i + j;
		}
	}
}

void Print1D(double* arr, int size)
{
	for (int i = 0; i < size; ++i)
	{
		for (int j = 0; j < size; ++j)
		{
			std::cout << arr[i * size + j] << "\t";
		}
		std::cout << '\n';
	}
}

void MultiplySingleThread(double* A, double* B, double* C, int size)
{
	for (int i = 0; i < size * size; ++i)
	{
		C[i] = 0.0;
	}

	for (int i = 0; i < size; ++i)
	{
		for (int j = 0; j < size; ++j)
		{
			double sum = 0.0;
			for (int k = 0; k < size; ++k)
			{
				sum += A[i * size + k] * B[k * size + j];
			}
			C[i * size + j] = sum;
		}
	}
}

void MultiplyPartOfMatrix(double* A, double* B, double* C, int size, int startRow, int endRow)
{
	for (int i = startRow; i < endRow; ++i)
	{
		for (int j = 0; j < size; ++j)
		{
			double sum = 0.0;
			for (int k = 0; k < size; ++k)
			{
				sum += A[i * size + k] * B[k * size + j];
			}
			C[i * size + j] = sum;
		}
	}
}

void MultiplyMultiThread(double* A, double* B, double* C, int size, int numThreads)
{
	for (int i = 0; i < size * size; ++i)
	{
		C[i] = 0.0;
	}

	if (numThreads > size)
	{
		numThreads = size;
	}

	std::vector<std::thread> threads;

	int rowsPerThread = size / numThreads;
	int extraRows = size % numThreads;

	int currentRow = 0; 

	for (int t = 0; t < numThreads; ++t)
	{
		int startRow = currentRow;
		int endRow = startRow + rowsPerThread;

		if (t < extraRows)
		{
			endRow += 1;
		}

		currentRow = endRow;

		threads.push_back(std::thread(MultiplyPartOfMatrix, A, B, C, size, startRow, endRow));
	}

	for (int t = 0; t < threads.size(); ++t)
	{
		threads[t].join();
	}
}

int main()
{
	int total = SIZE * SIZE;

	double* A = new double[total];
	double* B = new double[total];
	double* C_single = new double[total];
	double* C_multi = new double[total];

	Fill1D(A, SIZE);
	Fill1D(B, SIZE);

	std::cout << "Matrix A:\n";
	Print1D(A, SIZE);

	MultiplySingleThread(A, B, C_single, SIZE);
	std::cout << "\nResult (Single thread):\n";
	Print1D(C_single, SIZE);

	MultiplyMultiThread(A, B, C_multi, SIZE, 4);
	std::cout << "\nResult (Multi thread, 4 threads):\n";
	Print1D(C_multi, SIZE);

	delete[] A;
	delete[] B;
	delete[] C_single;
	delete[] C_multi;

	return 0;
}
