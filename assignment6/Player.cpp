#include "Player.h"

std::string  Player::GetName() const
{
	return mName;
}

int Player::GetStat(Stats stat) const
{
	return mStats[stat];
}

void Player::SetStat(Stats stat, int value)
{
	mStats[stat] = value;
}

bool Player::isAlive() const
{
	return mStats[0]>0;
}
