#pragma once
#include<iostream>
#include<Array.h>
#include<Vector.h>

enum Stats
{
	Health,
	Attack,
	Defense,
	Stamina,
	Speed
};

class Player
{
public:
	Player()
	{

	}

	Player(std::string name)
		:mName(name)
	{
		mStats[0] = 100;
		mStats[1] = rand() % 5 + 1;
		mStats[2] = rand() % 5 + 1;
		mStats[3] = rand() % 5 + 1;
		mStats[4] = rand() % 5 + 1;
	}

	int GetStat(Stats s)
	{
		switch (s)
		{
		case Health:
		{
			return mStats[0];
		}
		break;
		case Attack:
		{
			return mStats[1];
		}
		break;
		case Defense:
		{
			return mStats[2];
		}
		break;
		case Stamina:
		{
			return mStats[3];
		}
		break;
		case Speed:
		{
			return mStats[4];
		}
		break;
		default:
			break;
		}
	}

	void Display()
	{
		std::cout << "======== " << this->mName << " ========\n";
		std::cout << "Health: " << mStats[0] << "\n";
		std::cout << "Attack: " << mStats[1] << "\n";
		std::cout << "Defense: " << mStats[2] << "\n";
		std::cout << "Stamina: " << mStats[3] << "\n";
		std::cout << "Speed: " << mStats[4] << "\n";
	}

	std::string GetName()
	{
		return mName;
	}

private:
	std::string mName;
	Array<int, 5> mStats;
};