#include <iostream>
#include <vector>
#include <random>
#include <numeric>
#include <chrono>
#include <omp.h>

// Функція паралельного обчислення
long long calculateSumOpenMP(std::vector<long long>& arr)
{
    if (arr.empty()) return 0;

    int activeLength = arr.size();

    while (activeLength > 1)
    {
        int numTasks = activeLength / 2;

        #pragma omp parallel for
        for (int i = 0; i < numTasks; i++)
        {
            int rightIndex = activeLength - 1 - i;
            arr[i] = arr[i] + arr[rightIndex];
        }

        activeLength = (activeLength + 1) / 2;
    }

    return arr[0];
}

// Функція послідовного обчислення (для перевірки)
long long calculateSumSequential(std::vector<long long> arr)
{
    if (arr.empty()) return 0;

    int activeLength = arr.size();

    while (activeLength > 1)
    {
        int numTasks = activeLength / 2;
        for (int i = 0; i < numTasks; i++)
        {
            int rightIndex = activeLength - 1 - i;
            arr[i] = arr[i] + arr[rightIndex];
        }
        activeLength = (activeLength + 1) / 2;
    }
    return arr[0];
}

int main()
{
    const int ARRAY_LENGTH = 1000000;
    const int MAX_RANDOM_VALUE = 10;

    std::vector<long long> arr(ARRAY_LENGTH);

    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(0, MAX_RANDOM_VALUE);

    for (int i = 0; i < ARRAY_LENGTH; ++i)
    {
        arr[i] = dis(gen);
    }

    std::cout << "Array Size: " << ARRAY_LENGTH << std::endl;

    // Послідовне виконання
    std::cout << "\n--- Sequential Execution ---" << std::endl;
    auto startTimeSeq = std::chrono::high_resolution_clock::now();

    long long sequentialSum = calculateSumSequential(arr);

    auto endTimeSeq = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> durationMsSeq = endTimeSeq - startTimeSeq;

    std::cout << "Reference Sum: " << sequentialSum << std::endl;
    std::cout.precision(4);
    std::cout << "Time: " << std::fixed << durationMsSeq.count() << " ms" << std::endl;

    // Паралельне
    int numThreads = omp_get_max_threads();
    omp_set_num_threads(numThreads);
    std::cout << "\n--- Parallel Execution (OpenMP, " << numThreads << " threads) ---" << std::endl;

    auto startTimePar = std::chrono::high_resolution_clock::now();

    long long parallelSum = calculateSumOpenMP(arr);

    auto endTimePar = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> durationMsPar = endTimePar - startTimePar;

    std::cout << "Parallel Sum: " << parallelSum << std::endl;
    std::cout << "Time: " << std::fixed << durationMsPar.count() << " ms" << std::endl;

    // std::cout << "\nПеревірка: " << (sequentialSum == parallelSum ? "SUCCESS" : "FAIL") << std::endl;

    return 0;
}