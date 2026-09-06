#pragma once
#include "Player.h"
#include <Vector.h>

class Team
{
public:
	Team(std::string name)
		:mName(name)
	{
	}

	void Initialize(int numPlayers);

	Player* GetNextBattlingPlayer();
	void DamagePlayer(Player* player);
	int GetRemainingPlayers();
	void OrderPlayers();
	void StartTurn();
	std::string GetName() const;
private:
	std::string mName;
	Vector<Player> mPlayers;
};
