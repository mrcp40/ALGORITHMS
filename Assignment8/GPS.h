#pragma once
#include <Vector.h>
#include <WeightedGraph.h>
#include "City.h"

class GPS
{
public:
	void AddCity(const std::string& name, const Vector2& pos);
	void ConnectCities(const City& a, const City& b);
	float FindPath(const City& from, const City& to, Vector<const City*>& pathOutput);
private:
	std::size_t GetCityIndex(const City& city );
	Vector<City> mCitites;
	WeightedGraph<City, float> mCityGraph;
};