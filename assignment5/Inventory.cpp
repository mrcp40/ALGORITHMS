#include "Inventory.h"

Inventory* Inventory::Get()
{
	static Inventory sInstance;
	return &sInstance;
}

void Inventory::PickupKey(const std::string& keyName, int amount)
{
	if (!mKeys.Has(keyName))
	{
		KeyItem item(keyName);
		item.Add(amount);
		mKeys.Insert(keyName, item);
		return;
	}
	KeyItem* key = new KeyItem();
	mKeys.Find(keyName, *key);
	mKeys.Remove(keyName);
	key->Add(amount);
	PickupKey(keyName, key->GetCount());
}

void Inventory::UseKey(const std::string& keyName, int amount)
{
	KeyItem* item = new KeyItem();
	mKeys.Find(keyName, *item);
	item->Consume(amount);
	mKeys.Remove(keyName);
	if (item->GetCount() > 0)
	{
		PickupKey(keyName, item->GetCount());
	}
}

void Inventory::ObtainKey(Vector<std::string>& outValue)
{
	mKeys.ObtainKeys(outValue);
}

void Inventory::PrintKey(const std::string& keyName)
{
	KeyItem tmp;
	mKeys.Find(keyName, tmp);
	tmp.Print();
}

bool Inventory::HasKey(const std::string& keyName)
{
	return mKeys.Has(keyName);
}
