#pragma once
#include <Vector2.h>
#include <string>


class City
{
public:
	City(){}
	City(std::string name,Vector2 pos)
		:mName(name),mPosition(pos)
	{ }
	std::string GetName()const;
	Vector2 GetPosition()const;
private:
	std::string mName;
	Vector2 mPosition;
};