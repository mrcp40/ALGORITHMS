#pragma once

#include <string>
#include <functional>
#include "Vector.h"

namespace Global
{
	inline std::size_t HashFunction(const std::string& str)
	{
		std::size_t hash = 0;
		for (std::size_t i = 0; i < str.size(); ++i)
		{
			hash = (~hash << i) + (std::size_t)(str[i]);
		}
		return hash;
	}
}

template<typename T>
void Swap(T& a, T& b)
{
	T tmp = a;
	a = b;
	b = tmp;
}

template<typename T, typename Compare = std::less<T>>
void BubbleSort(Vector<T>& values, Compare sortFunc = Compare{})
{
	std::size_t size = values.Size();
	for (std::size_t i = 0; i < size - 1; ++i)
	{
		for (std::size_t j = 0; j < size - i - 1; ++j)
		{
			if (sortFunc(values[j + 1], values[j]))
			{
				Swap(values[j + 1], values[j]);
			}
		}
	}
}

template<typename T, typename Compare = std::less<T>>
void SelectionSort(Vector<T>& values, Compare sortFunc = Compare{})
{
	std::size_t size = values.Size();
	for (std::size_t i = 0; i < size - 1; ++i)
	{
		std::size_t minIndex = i;
		for (std::size_t j = i + 1; i < size; ++j)
		{
			if (sortFunc(values[j], values[minIndex]))
			{
				minIndex = j;
			}
		}
		if (i != minIndex)
		{
			Swap(values[i], values[minIndex]);
		}
	}
}

template<typename T, typename Compare = std::less<T>>
void InsertionSort(ContainerIterator<T> begin, ContainerIterator<T> end, Compare sortFunc = Compare())
{
	if (begin == end)
	{
		return;
	}

	for (ContainerIterator<T> iter = begin + 1; iter != end; ++iter)
	{
		T key = *iter;
		ContainerIterator<T> j = iter;
		while (j > begin)
		{
			if (sortFunc(key, *(j - 1)))
			{
				*j = *(j - 1);
				--j;
			}
			else
			{
				break;
			}
		}
		*j = key;
	}
}

namespace MergeSortHelpers
{
	template<typename T, typename Compare>
	void Merge(ContainerIterator<T> left, ContainerIterator<T> mid, ContainerIterator<T> right, Compare sortFunc)
	{
		Vector<T> tmp;
		tmp.Reserve(right - left);
		ContainerIterator<T> tempLeft = left;
		ContainerIterator<T> tempRight = mid;
		while (tempLeft != mid && tempRight != right)
		{
			if (sortFunc(*tempLeft, *tempRight))
			{
				tmp.PushBack(*tempLeft);
				++tempLeft;
			}
			else
			{
				tmp.PushBack(*tempRight);
				++tempRight;
			}
		}
		while (tempLeft != mid)
		{
			tmp.PushBack(*tempLeft);
			++tempLeft;
		}
		while (tempRight != right)
		{
			tmp.PushBack(*tempRight);
			++tempRight;
		}
		for (std::size_t i = 0; i < tmp.Size(); ++i)
		{
			*(left + i) = tmp[i];
		}
	}
}
template<typename T, typename Compare = std::less<T>>
void MergeSort(ContainerIterator<T> begin, ContainerIterator<T> end, Compare sortFunc = Compare())
{
	std::size_t size = end - begin;
	if (size > 1)
	{
		std::size_t half = size / 2;
		ContainerIterator<T> mid = begin + half;
		MergeSort(begin, mid, sortFunc);
		MergeSort(mid, end, sortFunc);
		MergeSortHelpers::Merge(begin, mid, end, sortFunc);
	}
}

namespace QuickSortHelper
{
	template<typename T, typename Compare>
	ContainerIterator<T> Partition(ContainerIterator<T> begin, ContainerIterator<T> end, Compare sortFunc)
	{
		ContainerIterator<T> pivot = end - 1;
		ContainerIterator<T> i = begin;
		for (ContainerIterator<T> j = begin; j != pivot; ++j)
		{
			if (sortFunc(*j, *pivot))
			{
				Swap(*j, *i);
				++i;
			}
		}
		Swap(*i, *pivot);
		return i;
	}
}
template<typename T, typename Compare = std::less<T>>
void QuicknSort(ContainerIterator<T> begin, ContainerIterator<T> end, Compare sortFunc = Compare())
{
	if ((end - begin) > 1)
	{
		ContainerIterator<T> p = QuickSortHelper::Partition(begin, end, sortFunc);
		QuicknSort(begin, p, sortFunc);
		QuicknSort(p + 1, end, sortFunc);
	}
}

template<typename T, typename Compare = std::less<T>>
void BucketSort(ContainerIterator<T> begin, ContainerIterator<T> end)
{
	ContainerIterator<T> maxValue = begin;
	for (ContainerIterator<T> iter = begin + 1; iter != end; ++iter)
	{
		if (*maxValue < *iter)
		{
			maxValue = iter;
		}
	}

	std::size_t size = end - begin;
	Vector<Vector<T>> buckets;
	buckets.Resize(size);
	for (ContainerIterator<T> iter = begin; iter != end; ++iter)
	{
		std::size_t bucketIndex = (size - 1) * (*iter) / (*maxValue);
		buckets[bucketIndex].PushBack(*iter);
	}

	for (std::size_t i = 0; i < size; ++i)
	{
		InsertionSort(buckets[i].Begin(), buckets[i].End());
	}

	ContainerIterator<T> iter = begin;
	for (std::size_t i = 0; i < size; ++i)
	{
		for (std::size_t j = 0; j < buckets[i].Size(); ++j)
		{
			(*iter) = buckets[i][j];
			++iter;
		}
	}
}


namespace HeapSortHelper
{
	template<typename T, typename Compare>
	void Heapify(ContainerIterator<T> begin, ContainerIterator<T> root, std::size_t count, Compare sortFunc)
	{
		ContainerIterator<T> largest = root;
		ContainerIterator<T> i = begin + (2 * (root - begin) + 1);
		ContainerIterator<T> j = begin + (2 * (root - begin) + 2);

		if (i < begin + count && sortFunc(*largest, *i))
		{
			largest = i;
		}
		if (j < begin + count && sortFunc(*largest, *j))
		{
			largest = j;
		}
		if (largest != root)
		{
			Swap(*root, *largest);
			Heapify(begin, largest, count, sortFunc);
		}
	}
}
template<typename T, typename Compare = std::less<T>>
void HeapSort(ContainerIterator<T> begin, ContainerIterator<T> end, Compare sortFunc = Compare())
{
	int count = (end - begin);
	if (count <= 1)
	{
		return;
	}

	for (ContainerIterator<T> iter = begin + (count / 2) - 1; iter >= begin; --iter)
	{
		HeapSortHelper::Heapify(begin, iter, count, sortFunc);
	}
	for (ContainerIterator<T> iter = end - 1; iter > begin; --iter)
	{
		Swap(*begin, *iter);
		HeapSortHelper::Heapify(begin, begin, iter - begin, sortFunc);
	}
}

namespace IntroSortHelper
{
	template<typename T, typename Compare>
	void InstroSortUtil(ContainerIterator<T> begin, ContainerIterator<T>end, int depthLimit, Compare sortFunc)
	{
		std::size_t count = end - begin;
		if (count < 16)
		{
			InsertionSort(begin, end, sortFunc);
			return;
		}
		if (depthLimit <= 0)
		{
			HeapSort(begin, end, sortFunc);
			return;
		}
		ContainerIterator<T> p = QuickSortHelper::Partition(begin, end, sortFunc);
		InstroSortUtil(begin, p, depthLimit - 1, sortFunc);
		InstroSortUtil(p + 1, end, depthLimit - 1, sortFunc);
	}
}
template<typename T, typename Compare = std::less<T>>
void IntroSort(ContainerIterator<T> begin, ContainerIterator<T> end, Compare sortFunc = Compare())
{
	std::size_t count = end - begin;
	if (count > 1)
	{
		int depthLimit = 2 * std::log2(count);
		IntroSortHelper::InstroSortUtil(begin, end, depthLimit, sortFunc);
	}
}