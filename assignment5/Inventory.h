#pragma once
#include <Map.h>
#include "KeyItem.h"

class Inventory
{
public:
	static Inventory* Get();
	void PickupKey(const std::string& keyName, int amount);
	void UseKey(const std::string& keyName, int amount);
	void ObtainKey(Vector<std::string>& outValue);
	void PrintKey(const std::string& keyName);
	bool HasKey(const std::string& keyName);
private:
	Map<std::string, KeyItem>  mKeys;
};