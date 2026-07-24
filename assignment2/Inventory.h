#pragma once
#include"Item.h"
#include<Vector.h>
#include<PriorityQueue.h>

ItemType IntToItemType(int index)
{
	switch (index)
	{
	case 0:
		return SmallHealth;
		break;
	case 1:
		return MedHealth;
		break;
	case 2:
		return LargeHealth;
		break;
	case 3:
		return ManaPotion;
		break;
	case 4:
		return EnergyDrink;
		break;
	case 5:
		return LightningSpell;
		break;
	case 6:
		return FireballScroll;
		break;
	case 7:
		return IceBomb;
		break;
	case 8:
		return Grenade;
		break;
	case 9:
		return SmokeBomb;
		break;
	case 10:
		return FlashBang;
		break;
	case 11:
		return ThrowingKnife;
		break;
	case 12:
		return PoisonAntidote;
		break;
	case 13:
		return SpeedBoost;
		break;
	case 14:
		return StrengthPotion;
		break;
	case 15:
		return InvisibilityPotion;
		break;
	case 16:
		return RationPack;
		break;
	case 17:
		return Bandage;
		break;
	case 18:
		return RepairKit;
		break;
	case 19:
		return TeleportScroll;
		break;
	default:
		break;
	}
}

int RandomNumber(int min, int max)
{
	int random_number = rand() % (max - min + 1) + min;
	return random_number;
}

class Inventory
{
public:

	struct CompareCount
	{
		bool operator()(Item& a, Item& b)
		{
			return a.GetCount() < b.GetCount();
		}
	};

	void Initialize()
 	{
		for (int i = 0; i < 10; ++i)
		{
			AddItem(IntToItemType(i));
		}
	}

	void AddItem(ItemType itemType)
	{
		if (mIventory.Size() > 0)
		{
			for (int i = 0; i < mIventory.Size(); ++i)
			{
				if (mIventory[i].GetItemType() == itemType)
				{
					mIventory[i].AddItem();
					return;
				}
			}
		}
		Item temp = { itemType,RandomNumber(-7,7) };
		mIventory.PushBack(temp);
	}

	void DisplayInventory()
	{
		PriorityQueue<Item, CompareCount> pQ;
		for (int i = 0; i < mIventory.Size(); ++i)
		{
			pQ.Push(mIventory[i]);
		}

		while (!pQ.Empty())
		{
			pQ.Top().PrintItem();
			pQ.Pop();
		}
	}

	
private:
	Vector<Item> mIventory;
};