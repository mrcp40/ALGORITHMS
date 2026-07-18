#include"Player.h"
#include<random>

void Fight(Player& a, Player& b)
{
	auto PlayerScore = [](Player a, Player b)
		{
			return a.GetStat(Health) - b.GetStat(Attack) * b.GetStat(Stamina) - a.GetStat(Defense) * a.GetStat(Speed);
		};
	std::cout << "\n\n";
	std::cout << a.GetName() << " score: " << PlayerScore(a, b) << "\n";
	std::cout << b.GetName() << " score: " << PlayerScore(b, a) << "\n";
	std::cout << "\n\n";

	if (PlayerScore(a, b) > PlayerScore(b, a))
	{
		std::cout << a.GetName() << " win!!\n";
	}
	else if (PlayerScore(b, a) > PlayerScore(a, b))
	{
		std::cout << b.GetName() << " win!!\n";
	}
	else
	{
		std::cout << "tie!\n";
		int flipCoin = rand() % 10 + 1;
		if (flipCoin <= 5)
		{
			std::cout << a.GetName() << " win!!\n";
		}
		else
		{
			std::cout << b.GetName() << " win!!\n";
		}
	}

}


int main()
{
	std::srand(std::time(NULL));

	Vector<Player> players;
	Vector<std::string> names;
	names.PushBack("Atticus");
	names.PushBack("Beatrice");
	names.PushBack("Sebastian");
	names.PushBack("Cordelia");
	names.PushBack("Julian");
	names.PushBack("Margaux");
	names.PushBack("Arlo");
	names.PushBack("Luna");
	names.PushBack("Milo");
	names.PushBack("Iris");
	names.PushBack("Ezra");
	names.PushBack("Nova");
	names.PushBack("River");
	names.PushBack("Willow");
	names.PushBack("Forrest");
	names.PushBack("Hazel");
	names.PushBack("Jasper");
	names.PushBack("Elowen");
	names.PushBack("Cassian");
	names.PushBack("Lyra");
	names.PushBack("Leander");
	names.PushBack("Odette");
	names.PushBack("Peregrine");
	names.PushBack("Seraphina");
	names.PushBack("Felix");
	names.PushBack("Aurora");

	for (int i = 0; i < 10; ++i)
	{
		players.PushBack(names[i]);
	}
	for (int i = 0; i < players.Size(); ++i)
	{
		std::cout << "Player " << i + 1;
		players[i].Display();
	}
	for (int i = 0; i < 6; ++i)
	{
		players.PopBack();
	}

	std::cout << "========= 6 player removed =========\n\n";
	for (int i = 10; i < 26; ++i)
	{
		players.PushBack(names[i]);
	}
	for (int i = 0; i < players.Size(); ++i)
	{
		std::cout << "Player " << i + 1;
		players[i].Display();
		std::cout << "\n";
	}


	int playerA = rand() % 20;
	int playerB = rand() % 20;

	std::cout << "========= FIGHT =========\n";
	players[playerA].Display();
	players[playerB].Display();
	Fight(players[playerA], players[playerB]);

}

