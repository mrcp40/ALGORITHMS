#pragma once
#include "House.h"

class City
{
public:
	void AddHouse(const std::string& name, const Vector2& pos);
	void ConnectAllHouses();
	float GetTotalRoadDistancePrim();
	float GetTotalRoadDistanceKruskal();
private:
	Vector<House> mHouses;
	MTSGraph<House, float> mHousesGraph;
	MSTGraphK<House, float> mHouseEdgesGraph;
};