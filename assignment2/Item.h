#pragma once
#include<iostream>

enum ItemType
{
	SmallHealth,
	MedHealth,
	LargeHealth,
	ManaPotion,
	EnergyDrink,
	LightningSpell,
	FireballScroll,
	IceBomb,
	Grenade,
	SmokeBomb,
	FlashBang,
	ThrowingKnife,
	PoisonAntidote,
	SpeedBoost,
	StrengthPotion,
	InvisibilityPotion,
	RationPack,
	Bandage,
	RepairKit,
	TeleportScroll
};

const char* ItemTypeToString(ItemType type) {
	static const char* names[] = {
		"SmallHealth",
		"MedHealth",
		"LargeHealth",
		"ManaPotion",
		"EnergyDrink",
		"LightningSpell",
		"FireballScroll",
		"IceBomb",
		"Grenade",
		"SmokeBomb",
		"FlashBang",
		"ThrowingKnife",
		"PoisonAntidote",
		"SpeedBoost",
		"StrengthPotion",
		"InvisibilityPotion",
		"RationPack",
		"Bandage",
		"RepairKit",
		"TeleportScroll"
	};
	return names[static_cast<int>(type)];
}

class Item
{
public:
	Item()
	{

	}

	Item(ItemType itemType, int value)
		:mItemType(itemType), mValue(value)
	{
		mName = ItemTypeToString(itemType);
		mCount = 0;
	}

	void PrintItem() const
	{
		std::cout << mName << ", Value: " << mValue << ", Count: " << mCount << "\n";
	}

	void ConsumeItem()
	{
		if (mCount > 0)
		{
			PrintItem();
			std::cout << "this item has been consumed\n";
			--mCount;
		}
		else
		{
			std::cout << "dont have this item\n";
			PrintItem();
		}
	}
	void AddItem()
	{
		++mCount;
		std::cout << "item added\n";
		PrintItem();
	}

	ItemType GetItemType()
	{
		return mItemType;
	}

	int GetCount()
	{
		return mCount;
	}

private:
	ItemType mItemType;
	std::string mName;
	int mValue;
	int mCount;
};