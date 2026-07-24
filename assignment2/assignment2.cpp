#include <iostream>
#include<PriorityQueue.h>
#include"Inventory.h"

int main()
{
	Inventory inventory;
	inventory.Initialize();

	for (int i = 0; i < 100; ++i)
	{
		inventory.AddItem(IntToItemType(RandomNumber(0, 19)));
	}

	std::cout << "=====================================\n\n";
	inventory.DisplayInventory();
}
