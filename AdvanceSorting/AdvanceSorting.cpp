#include <iostream>
#include <Global.h>

template<typename T>
void PrintVector(Vector<T>& numbers)
{
	for (int i = 0; i < numbers.Size(); ++i)
	{
		std::cout << numbers[i] << " ";
	}
	std::cout << "\n";
}

void Exercise1InsertionSort()
{
	std::cout << "Insertion Sort:\n";
	Vector<int> numbers;
	for (int i = 0; i < 20; ++i)
	{
		int value = 1 + (rand() % 100);
		numbers.PushBack(value);
		std::cout << value << " ";

	}
	std::cout << "\nSorting\n";
	InsertionSort(numbers.Begin(), numbers.End(), std::greater<int>());
	PrintVector(numbers);
}

void Exercise2MergeSort()
{
	std::cout << "Merge Sort:\n";
	Vector<int> numbers;
	for (int i = 0; i < 20; ++i)
	{
		int value = 1 + (rand() % 100);
		numbers.PushBack(value);
		std::cout << value << " ";

	}
	std::cout << "\nSorting\n";
	MergeSort(numbers.Begin(), numbers.End(), std::greater<int>());
	PrintVector(numbers);
}

void Exercise3QuickSort()
{
	std::cout << "Quick Sort:\n";
	Vector<int> numbers;
	for (int i = 0; i < 20; ++i)
	{
		int value = 1 + (rand() % 100);
		numbers.PushBack(value);
		std::cout << value << " ";

	}
	std::cout << "\nSorting\n";
	QuicknSort(numbers.Begin(), numbers.End(), std::greater<int>());
	PrintVector(numbers);
}

void Exercise4BucketSort()
{
	std::cout << "Bucket Sort:\n";
	Vector<int> numbers;
	for (int i = 0; i < 20; ++i)
	{
		int value = 1 + (rand() % 100);
		numbers.PushBack(value);
		std::cout << value << " ";

	}
	std::cout << "\nSorting\n";
	BucketSort(numbers.Begin(), numbers.End());
	PrintVector(numbers);
}

void Exercise5HeapSort()
{
	std::cout << "Heap Sort:\n";
	Vector<int> numbers;
	for (int i = 0; i < 20; ++i)
	{
		int value = 1 + (rand() % 100);
		numbers.PushBack(value);
		std::cout << value << " ";

	}
	std::cout << "\nSorting\n";
	HeapSort(numbers.Begin(), numbers.End());
	PrintVector(numbers);
}

void Exercise6IntroSort()
{
	std::cout << "Intro Sort:\n";
	Vector<int> numbers;
	for (int i = 0; i < 100; ++i)
	{
		int value = 1 + (rand() % 10000);
		numbers.PushBack(value);
		std::cout << value << " ";

	}
	std::cout << "\nSorting\n";
	IntroSort(numbers.Begin(), numbers.End());
	PrintVector(numbers);
}

int main()
{
	//Exercise1InsertionSort();
	//Exercise2MergeSort();
	//Exercise3QuickSort();
	//Exercise4BucketSort();
	//Exercise5HeapSort();
	Exercise6IntroSort();
}