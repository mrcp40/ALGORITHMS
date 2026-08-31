#include <iostream>
#include "Inventory.h"

int main()
{
	Inventory* myInventory=Inventory::Get();
	Vector<std::string> keyNames;
	keyNames.PushBack("key1");
	keyNames.PushBack("key2");
	keyNames.PushBack("key3");
	keyNames.PushBack("key4");
	keyNames.PushBack("key5");
	keyNames.PushBack("key6");
	keyNames.PushBack("key7");
	keyNames.PushBack("key8");
	keyNames.PushBack("key9");
	keyNames.PushBack("key10");
	keyNames.PushBack("key11");
	keyNames.PushBack("key12");
	keyNames.PushBack("key13");
	keyNames.PushBack("key14");
	keyNames.PushBack("key15");
	keyNames.PushBack("key16");
	keyNames.PushBack("key17");
	keyNames.PushBack("key18");
	keyNames.PushBack("key19");
	keyNames.PushBack("key20");
	for (int i = 0; i < 100; ++i)
	{
		myInventory->PickupKey(keyNames[rand() % keyNames.Size()],1);
	}


	Vector<std::string> keys;
	myInventory->ObtainKey(keys);
	for (int i = 0 ; i < keys.Size(); ++i)
	{
		myInventory->PrintKey(keys[i]);
	}

	std::cout << "\n\n";
	int doorsOpened = 0;
	int doorsClosed = 0;
	bool end = false;
	std::cout << "Game Loop:\n";
	while (!end)
	{
		std::string input;
		std::cout << "1. open a door\n2. obtain a key\n3. exit\n";
		std::cin >> input;
		std::string key;
		switch (std::stoi(input))
		{
		case 1:
			key = keys[rand() % keyNames.Size()];
			std::cout << "You arrive at a door and need a" <<key <<"\n";
			if (myInventory->HasKey(key))
			{
				std::cout << "You have the " << key << " and have unlocked the door\n";
				myInventory->UseKey(key, 1);
				doorsOpened++;
			}
			else
			{
				std::cout << "You do not have the " << key << " the door will remain locked\n";
				doorsClosed++;
			}
			break;
		case 2:
			key = keyNames[rand() % keyNames.Size()];
			myInventory->PickupKey(key,1);
			std::cout << "you picked up "<<key<<"\n";
			myInventory->PickupKey(key,1);
			break;
		case 3:
			for (int i = 0; i < keys.Size(); ++i)
			{
				myInventory->PrintKey(keys[i]);
			}
			std::cout << "Amount of doors unlocked:" << doorsOpened << "\n";
			std::cout << "Amount of doors fail to unlocked:" << doorsClosed << "\n";
			end = true;
			break;
		default:
			break;
		}

	}
}

