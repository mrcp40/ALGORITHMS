#pragma once
#include "Vector.h"


template<typename T>
class Queue
{
public:
	void Enqueue(const T& value)
	{
		mValues.PushBack(value);
	}

	void Dequeue()
	{
		assert(!Empty(), "[ERROR] trying to dequeue an empty queue!");
		mValues.PopFront();
	}

	const T& Front() const
	{
		assert(!Empty(), "[ERROR] trying to view the front of an empty queue!");
		return mValues[0];
	}

	std::size_t Size() const
	{
		return mValues.Size();
	}

	bool Empty() const
	{
		return mValues.Size() == 0;
	}

private:
	Vector<T> mValues;
};