#include "GPS.h"

void GPS::AddCity(const std::string& name, const Vector2& pos)
{
	if (mCitites.Size() > 0)
	{
		for (std::size_t i = 0; i < mCitites.Size(); ++i)
		{
			if (mCitites[i].GetName() == name || mCitites[i].GetPosition() == pos)
			{
				return;
			}
		}
	}
	City* newCity = new City(name, pos);
	mCitites.PushBack(*newCity);
	mCityGraph.AddItem(newCity);
}

void GPS::ConnectCities(const City& a, const City& b)
{
	std::size_t aIndex = GetCityIndex(a);
	std::size_t bIndex = GetCityIndex(b);
	int distance = a.GetPosition().Distance(b.GetPosition());
	mCityGraph.AddEdge(aIndex, bIndex, distance);
}

float GPS::FindPath(const City& from, const City& to, Vector<const City*>& pathOutput)
{
	std::size_t fromIndex = GetCityIndex(from);
	std::size_t toIndex = GetCityIndex(to);

	float distance=mCityGraph.GetPath(fromIndex, toIndex, pathOutput);



	return distance;
}

std::size_t GPS::GetCityIndex(const City& city)
{
	for (std::size_t i = 0; i < mCitites.Size(); ++i)
	{
		if (mCitites[i].GetName() == city.GetName() && mCitites[i].GetPosition() == city.GetPosition())
		{
			return i;
		}
	}
}
