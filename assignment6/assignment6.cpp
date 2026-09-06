#include <iostream>
#include "Team.h"

int main()
{
	srand(time(NULL));

	Team teamA("Team A");
	Team teamB("Team B");

	teamA.Initialize(20);
	teamB.Initialize(20);

	while (teamA.GetRemainingPlayers() > 0 && teamB.GetRemainingPlayers() > 0)
	{

		teamA.StartTurn();
		teamB.StartTurn();


		Player* teamAPlayer = nullptr;
		Player* teamBPlayer = nullptr;
		do
		{
			teamAPlayer = teamA.GetNextBattlingPlayer();
			teamBPlayer = teamB.GetNextBattlingPlayer();
			if (teamAPlayer == nullptr || teamBPlayer == nullptr)
			{
				break;
			}
			if (teamAPlayer->GetStat(Stats::Speed) >= teamBPlayer->GetStat(Stats::Speed))
			{
				teamB.DamagePlayer(teamAPlayer);
			}
			else
			{
				teamA.DamagePlayer(teamBPlayer);
			}
			teamA.OrderPlayers();
			teamB.OrderPlayers();

		} while (teamAPlayer != nullptr && teamBPlayer != nullptr);
	}

	if (teamA.GetRemainingPlayers() > 0)
	{
		std::cout << teamA.GetName() << " win!";
	}
	if (teamB.GetRemainingPlayers() > 0)
	{
		std::cout << teamB.GetName() << " win!";
	}
}
