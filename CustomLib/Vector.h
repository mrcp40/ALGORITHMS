#pragma once
#include<cstddef>
#include<utility>
#include<cassert>
#include"ContainerIterator.h"

template<typename T>
class Vector
{
public:
	Vector()
		:mValues(nullptr)
		, mCapacity(0)
		, mSize(0)
	{

	}
	~Vector()
	{
		if (mValues != nullptr)
		{
			delete[] mValues;
			mValues = nullptr;
		}
		mCapacity = 0;
		mSize = 0;
	}

	Vector(const Vector& other)
	{
		if (other.mCapacity > 0)
		{
			mValues = new T[other.mCapacity];
			for (std::size_t i = 0; i < other.mCapacity; ++i)
			{
				mValues[i] = other.mValues[i];
			}
		}
		mCapacity = other.mCapacity;
		mSize = other.mSize;
	}

	Vector& operator=(const Vector& other)
	{
		if (mValues != nullptr)
		{
			delete[] mValues;
			mValues = nullptr;
		}
		if (other.mCapacity > 0)
		{
			mValues = new T[other.mCapacity];
			for (std::size_t i = 0; i < other.mCapacity; ++i)
			{
				mValues[i] = other.mValues[i];
			}
		}
		mCapacity = other.mCapacity;
		mSize = other.mSize;
		return *this;
	}

	Vector(Vector&& other)
	{
		mValues = std::move(other.mValues);
		mCapacity = other.mCapacity;
		mSize = other.mSize;

		other.mValues = nullptr;
		other.mCapacity = 0;
		other.mSize = 0;
	}

	Vector& operator=(Vector&& other)
	{
		if (mValues != nullptr)
		{
			delete[] mValues;
			mValues = nullptr;
		}
		mValues = std::move(other.mValues);
		mCapacity = other.mCapacity;
		mSize = other.mSize;

		other.mValues = nullptr;
		other.mCapacity = 0;
		other.mSize = 0;
		return *this;
	}

	//vector预定内存的实现
	void Reserve(std::size_t capacity)
	{
		if (capacity > mCapacity)
		{
			T* newValue = new T[capacity];

			for (std::size_t i = 0; i < mSize; ++i)
			{
				newValue[i] = mValues[i];
			}
			delete[] mValues;
			mValues = std::move(newValue);
			mCapacity = capacity;

		}
	}

	//重新设定vector的大小
	void Resize(std::size_t size, const T& initialValue = T())
	{
		if (size == mSize)
		{
			return;
		}
		if (size < mSize)
		{
			for (std::size_t i = size; i < mSize; ++i)
			{
				mValues[i].~T();
			}
		}
		else if (mSize < size)
		{
			std::size_t newCapacity = std::max(size, mCapacity * 2);
			Reserve(newCapacity);
			for (std::size_t i = mSize; i < size; ++i)
			{
				mValues[i] = initialValue;
			}
		}
		mSize = size;
	}
	void Clear()
	{
		Resize(0);
	}

	std::size_t Size() const
	{
		return mSize;
	}
	std::size_t Capacity() const
	{
		return mCapacity;
	}

	void PushBack(const T& value)
	{
		if (mSize >= mCapacity)
		{
			//若最大容量为0，设置初始值
			//不为0则双倍容量
			std::size_t newCapacity = (mCapacity == 0) ? 10 : mCapacity * 2;
			Reserve(newCapacity);
		}
		mValues[mSize] = value;
		++mSize;
	}

	void PopFront()
	{
		mValues[0].~T();
		for (std::size_t i = 0; i < mSize - 1; ++i)
		{
			mValues[i] = mValues[i + 1];
		}
		PopBack();
	}

	void PopBack()
	{
		assert(mSize > 0, "No element in the vector");
		Resize(mSize - 1);
	}

	T& operator[](std::size_t index)
	{
		assert(index < mSize, "index out of range");
		return mValues[index];
	}

	const T& operator[](std::size_t index) const
	{
		assert(index < mSize, "index out of range");
		return mValues[index];
	}

	using Iterator = ContainerIterator<T>;
	using Const_Iterator = ContainerIterator<const T>;
	Iterator Begin() { return Iterator(mValues); }
	Iterator End() { return Iterator(mValues + mSize); }
	Const_Iterator Begin()const { return Const_Iterator(mValues); }
	Const_Iterator End()const { return Const_Iterator(mValues + mSize); }

private:
	
	

	T* mValues = nullptr;
	std::size_t mCapacity = 0;  //最大容量
	std::size_t mSize = 0;      //当前容量(mSzie < mCapacity)
};