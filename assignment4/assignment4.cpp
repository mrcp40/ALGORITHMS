#include <iostream>
#include "Entity.h"
#include <Vector.h>
#include <string>
#include <Global.h>

struct SortByVector2
{
	bool operator()(Entity& a, Entity& b)
	{
		float aDis = a.GetPosition().DistanceSquared({0,0});
		float bDis = b.GetPosition().DistanceSquared({ 0.0 });
		return aDis < bDis;
	}
};

int main()
{
	Vector<Entity> myEntities;
	Entity player;
	player.Initialize("Player_Outfit_01");
	myEntities.PushBack(player);
	player.Initialize("Player_Outfit_02");
	myEntities.PushBack(player);
	Entity enemy;
	enemy.Initialize("Enemy_Zombie_Texture");
	for (int i = 0; i < 20; ++i)
	{
		myEntities.PushBack(enemy);
	}
	for (int j = 0; j < 3; ++j)
	{
		std::cout << j + 1 << ". =============================\n";
		for (int i = 0; i < myEntities.Size(); ++i)
		{
			myEntities[i].Update();
		}
		BubbleSort<Entity, SortByVector2>(myEntities);
		for (int i = 0; i < myEntities.Size(); ++i)
		{
			myEntities[i].Render();
		}
		std::cout << "\n\n";
	}
	
}
