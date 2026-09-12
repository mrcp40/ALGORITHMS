#include "City.h"

void City::AddHouse(const std::string& name, const Vector2& pos)
{
	if (mHouses.Size() > 0)
	{
		for (std::size_t i = 0; i < mHouses.Size(); ++i)
		{
			if (mHouses[i].GetName() == name || mHouses[i].GetPosition() == pos)
			{
				return;
			}
		}
	}
	House* newHouse = new House(name, pos);
	mHouses.PushBack(*newHouse);
	mHousesGraph.AddItem(newHouse);
	mHouseEdgesGraph.AddLink(newHouse);
}

void City::ConnectAllHouses()
{
	for (std::size_t i = 0; i < mHouses.Size(); ++i)
	{
		for (std::size_t j = i+1; j < mHouses.Size(); ++j)
		{
			int distance = mHouses[i].GetPosition().Distance(mHouses[j].GetPosition());
			if (distance > 75)
			{
				continue;
			}
			mHousesGraph.AddLink(i, j, distance);
			mHouseEdgesGraph.AddEdge(i, j, distance);
		}
	}

}

float City::GetTotalRoadDistancePrim()
{
	Vector<std::string> letters;
	letters.PushBack("A");
	letters.PushBack("B");
	letters.PushBack("C");
	letters.PushBack("D");
	letters.PushBack("E");
	letters.PushBack("F");
	letters.PushBack("G");
	letters.PushBack("H");
	letters.PushBack("I");
	letters.PushBack("J");
	letters.PushBack("K");
	letters.PushBack("L");
	letters.PushBack("M");


	Vector<const House*> mst;
	Vector<const House*> links;
	float totalWeight=0;
	mHousesGraph.ObtainMst(0, mst, links, totalWeight);
	std::cout << "Links:\n";
	for (std::size_t i = 0; i < links.Size(); ++i)
	{
		if (links[i] != nullptr)
		{
			std::cout<<letters[i]<<"-" << links[i]->GetName() << "\n";
		}
	}
	return totalWeight;
}

float City::GetTotalRoadDistanceKruskal()
{
	Vector<std::string> letters;
	letters.PushBack("A");
	letters.PushBack("B");
	letters.PushBack("C");
	letters.PushBack("D");
	letters.PushBack("E");
	letters.PushBack("F");
	letters.PushBack("G");
	letters.PushBack("H");
	letters.PushBack("I");
	letters.PushBack("J");
	letters.PushBack("K");
	letters.PushBack("L");
	letters.PushBack("M");


	Vector<const House*> mst;
	Vector<const House*> links;
	float totalWeight = 0;
	mHouseEdgesGraph.ObtainMST(mst, links, totalWeight);
	std::cout << "Links:\n";
	for (std::size_t i = 0; i < links.Size(); ++i)
	{
		if (links[i] != nullptr)
		{
			std::cout << letters[i] << "-" << links[i]->GetName() << "\n";
		}
	}
	return totalWeight;
}
