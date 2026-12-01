#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>

struct OrderRecord
{
	int studentId;
	int attemptNumber;
	int price;
};

int main()
{
	const int NUM_STUDENTS = 4;
	const int ATTEMPTS_PER_STUDENT = 150;
	const int BUN_PRICE = 30;

	int bunStock = 500;                 
	int cashRegister = 0;                
	std::vector<OrderRecord> orderLog;   
	orderLog.reserve(bunStock);

	std::mutex canteenMutex;         
	int failedAttempts = 0;

	auto studentTask = [&](int studentId)
		{
			for (int attempt = 1; attempt <= ATTEMPTS_PER_STUDENT; ++attempt)
			{
				std::lock_guard<std::mutex> lock(canteenMutex);

				if (bunStock > 0)
				{
					--bunStock;
					cashRegister += BUN_PRICE;
					orderLog.push_back({ studentId, attempt, BUN_PRICE });
				}
				else
				{
					++failedAttempts;
				}
			}
		};

	std::vector<std::thread> students;
	students.reserve(NUM_STUDENTS);

	for (int id = 1; id <= NUM_STUDENTS; ++id)
	{
		students.emplace_back(studentTask, id);
	}

	for (std::thread& th : students)
	{
		th.join();
	}

	std::cout << "=== Student Canteen Summary ===\n";
	std::cout << "Remaining buns in stock: " << bunStock << " pcs\n";
	std::cout << "Cash register balance: " << cashRegister << " UAH\n";
	std::cout << "Successful orders in log: " << orderLog.size() << "\n";
	std::cout << "Failed attempts (out of buns): " << failedAttempts << "\n";

	std::cout << "\nFirst 5 entries in the order log:\n";
	for (size_t i = 0; i < orderLog.size() && i < 5; ++i)
	{
		std::cout << "  #" << (i + 1)
			<< " - Student " << orderLog[i].studentId
			<< ", attempt " << orderLog[i].attemptNumber
			<< ", amount: " << orderLog[i].price << " UAH\n";
	}

	std::cout << "\nLast 5 entries in the order log:\n";
	size_t startIdx = orderLog.size() > 5 ? orderLog.size() - 5 : 0;
	for (size_t i = startIdx; i < orderLog.size(); ++i)
	{
		std::cout << "  #" << (i + 1)
			<< " - Student " << orderLog[i].studentId
			<< ", attempt " << orderLog[i].attemptNumber
			<< ", amount: " << orderLog[i].price << " UAH\n";
	}

	return 0;
}
