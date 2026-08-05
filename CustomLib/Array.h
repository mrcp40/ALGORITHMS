#pragma once

#include <cstddef>
#include <utility>
#include "ContainerIterator.h"

template<typename T, std::size_t N>
class Array
{
public:
	Array()
	{
		static_assert(N > 0, "Array must be at least 1");
		//分配内存
		mValues = new T[N];
	}
	Array(T initialValue)
	{
		static_assert(N > 0, "Array must be at least 1");
		mValues = new T[N];
		for (std::size_t i = 0; i < N; ++i)
		{
			mValues[i] = initialValue;
		}
	}
	~Array()
	{
		if (mValues != nullptr)
		{
			delete[] mValues;
			mValues = nullptr;
		}
	}
	Array(const Array& other)
	{
		mValues = new T[N];
		for (std::size_t i = 0; i < N; ++i)
		{
			mValues[i] = other.mValues[i];
		}
	}
	Array& operator=(const Array& rhs)
	{
		//若数组中已有数据，需要删除否则会内存溢出
		if (mValues != nullptr)
		{
			delete[] mValues;
			mValues = nullptr;
		}
		mValues = new T[N];
		for (std::size_t i = 0; i < N; ++i)
		{
			mValues[i] = rhs.mValues[i];
		}
		return *this;
	}
	Array(Array&& other)
	{
		mValues = std::move(other.mValues);
		other.mValues = nullptr;
	}
	Array& operator=(Array&& other)
	{
		if (mValues != nullptr)
		{
			delete[] mValues;
			mValues = nullptr;
		}
		mValues = std::move(other.mValues);
		other.mValues = nullptr;
		return *this;
	}
	//获取数组中数据的数量
	const std::size_t Size() const
	{
		return N;
	}
	//获取数组中的数据
	T* Data()
	{
		return mValues;
	}
	const T* Data() const
	{
		return mValues;
	}
	//赋予运算符[]
	T& operator[](std::size_t index)
	{
		return mValues[index];
	}
	const T& operator[](std::size_t index) const
	{
		return mValues[index];
	}
	using Iterator = ContainerIterator<T>;
	using Const_Iterator = ContainerIterator<const T>;
	Iterator Begin() { return Iterator(mValues); }
	Iterator End() { return Iterator(mValues + N); }
	Const_Iterator Begin()const { return Const_Iterator(mValues); }
	Const_Iterator End()const { return Const_Iterator(mValues + N); }

private:
	//T是选择的数据类型
	//指针指向这个数组所在的内存位置
	T* mValues = nullptr;
};