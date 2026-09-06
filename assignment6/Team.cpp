#include "Team.h"
#include <Global.h>

void Team::Initialize(int numPlayers)
{
	for (int i = 0; i < numPlayers; ++i)
	{
		Player newPlayer;
		mPlayers.PushBack(newPlayer);
	}
}

Player* Team::GetNextBattlingPlayer()
{
	OrderPlayers();
	for (std::size_t i = 0; i < mPlayers.Size(); ++i)
	{
		if (mPlayers[i].GetStat(Stats::AttackCount) > 0 && mPlayers[i].GetStat(Stats::Health) > 0)
		{
			return &mPlayers[i];
			break;
		}
	}
	return nullptr;
}

void Team::DamagePlayer(Player* player)
{
	int target = rand() % mPlayers.Size();
	while (mPlayers[target].GetStat(Stats::Health) <= 0)
	{
		target = rand() % mPlayers.Size();
	}
	int targetHealth = mPlayers[target].GetStat(Stats::Health);
	targetHealth -= player->GetStat(Stats::Attack);
	mPlayers[target].SetStat(Stats::Health, targetHealth);

	std::cout << player->GetName() << " attacked " << mPlayers[target].GetName() << " dealt " << player->GetStat(Stats::Attack) << " damage!\n";
	std::cout << mPlayers[target].GetStat(Stats::Health) << "\n";

	int targetSpeed = mPlayers[target].GetStat(Stats::Speed);
	int attackerSpeed = player->GetStat(Stats::Speed);
	int chance = (rand() % 100) + 1;
	if (chance >= 1 && chance <= 10)
	{
		attackerSpeed += 5;
		std::cout << player->GetName() << " speed increase 5!\n";
	}
	if (chance >= 1 && chance <= 25)
	{
		targetSpeed -= 10;
		std::cout << mPlayers[target].GetName() << " speed decrease 10!\n";
		if (targetSpeed < 5)
		{
			targetSpeed = 5;
		}
	}

	mPlayers[target].SetStat(Stats::Speed, targetSpeed);
	player->SetStat(Stats::Speed, attackerSpeed);
	player->SetStat(Stats::AttackCount, 0);
}

int Team::GetRemainingPlayers()
{
	int count = 0;
	for (std::size_t i = 0; i < mPlayers.Size(); ++i)
	{
		if (mPlayers[i].GetStat(Stats::Health) > 0)
		{
			++count;
		}
	}
	return count;
}

void Team::OrderPlayers()
{
	IntroSort(mPlayers.Begin(), mPlayers.End(),
		[](const Player& a, const Player& b)
		{
			int speedA = (a.GetStat(Stats::AttackCount) <= 0 || a.GetStat(Stats::Health) <= 0) ? 0 : a.GetStat(Stats::Speed);
			int speedB = (b.GetStat(Stats::AttackCount) <= 0 || b.GetStat(Stats::Health) <= 0) ? 0 : b.GetStat(Stats::Speed);
			return speedA > speedB;
		});
}

void Team::StartTurn()
{
	for (std::size_t i = 0; i < mPlayers.Size(); ++i)
	{
		mPlayers[i].SetStat(Stats::AttackCount, 1);
	}
	OrderPlayers();
}


std::string Team::GetName() const
{
	return mName;
}