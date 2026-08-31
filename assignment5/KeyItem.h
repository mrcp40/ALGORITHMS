#pragma once
#include <string>
#include <iostream>

class KeyItem
{
public:
	KeyItem() {}
	KeyItem(const std::string name) :mName(name) {}
	KeyItem(const std::string name, int amount) :mName(name), mCount(amount) {}

	void Add(int amount)
	{
		mCount += amount;
	}
	void Consume(int amount)
	{
		mCount -= amount;
	}
	int GetCount()const
	{
		return mCount;
	}
	void Print()
	{
		std::cout << mName << ": " << mCount << "\n";
	}
private:
	std::string mName;
	int mCount = 0;
};