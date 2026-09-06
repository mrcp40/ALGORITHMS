#pragma once
#include <string>
#include <array>
#include "Name.h"

enum Stats
{
	Health,
	Attack,
	Speed,
	AttackCount
};

class Player
{
public:
	Player()
	{
		mStats[0] = 100;
		mStats[2] = (rand() % 81) + 20;
		mStats[1] = (rand() % 16) + 5;
		mStats[3] = 1;
		mName=Name::GenerateRandomFirstName();
		std::cout << "Created player: " << mName<<" \n";
	}

	std::string GetName() const;

	int GetStat(Stats stat) const;
	void SetStat(Stats stat, int value);
	bool isAlive()const;

private:
	std::string mName;
	std::array<int, 4> mStats;
};
