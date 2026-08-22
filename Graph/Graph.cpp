#include <iostream>
#include <Graph.h>

void Exercise1()
{
	Graph<int> myGraph;
	Vector<int> graphData;
	for (int i = 0; i < 10; ++i)
	{
		graphData.PushBack(i);
	}

	for (int i = 0; i < graphData.Size(); ++i)
	{
		myGraph.AddItem(&graphData[i]);
	}

	myGraph.AddLink(0, 1);
	myGraph.AddLink(0, 2);
	myGraph.AddLink(0, 3);
	myGraph.AddLink(0, 6);
	myGraph.AddLink(1, 7);
	myGraph.AddLink(1, 4);
	myGraph.AddLink(3, 6);
	myGraph.AddLink(3, 9);
	myGraph.AddLink(5, 7);
	myGraph.AddLink(9, 4);
	myGraph.AddLink(2, 8);
	myGraph.AddLink(6, 8);

	myGraph.PrintGraph();


	Vector<const int*> connections;
	myGraph.GetAllConnectionsBFS(0, connections);

	for (int i = 0; i < connections.Size(); ++i)
	{
		std::cout << (*connections[i]) << " ";
	}
	std::cout << "\n";
	connections.Clear();
	myGraph.GetAllConnectionsDFS(0, connections);
	for (int i = 0; i < connections.Size(); ++i)
	{
		std::cout << (*connections[i]) << " ";
	}
	std::cout << "\n";

	int startIndex = 0;
	int endIndex = 9;
	Vector<const int*> path;
	if (myGraph.GetPathBFS(startIndex, endIndex, path))
	{
		std::cout << "there is a path!\n";
		for (int i = path.Size() - 1; i >= 0; --i)
		{
			std::cout << (*path[i]) << "->";
		}
		std::cout << "\n";
	}
	else
	{
		std::cout << "no path found!\n";
	}

	path.Clear();
	if (myGraph.GetPathDFS(startIndex, endIndex, path))
	{
		std::cout << "there is a path!\n";
		for (int i = path.Size() - 1; i >= 0; --i)
		{
			std::cout << (*path[i]) << "->";
		}
		std::cout << "\n";
	}
	else
	{
		std::cout << "no path found!\n";
	}
}

void Exercise2()
{
	Vector<std::string> cities;
	cities.PushBack("Vancouver");        //0
	cities.PushBack("Burnaby");          //1
	cities.PushBack("North_Vancouver");  //2
	cities.PushBack("Delta");            //3
	cities.PushBack("Richmond");         //4
	cities.PushBack("New_West");         //5
	cities.PushBack("Coquitlam");        //6
	cities.PushBack("Victoria");         //7
	cities.PushBack("Naniamo");          //8
	cities.PushBack("Quiznel");          //9
	cities.PushBack("Langley");          //10
	cities.PushBack("Abbotsford");       //11
	cities.PushBack("Maple_Ridge");      //12
	cities.PushBack("Port_Coquitlam");   //13
	cities.PushBack("Surrey");           //14

	Graph<std::string> vancouver;
	for (int i = 0; i < cities.Size(); ++i)
	{
		vancouver.AddItem(&cities[i]);
	}

	vancouver.AddLink(0, 1);
	vancouver.AddLink(0, 2);
	vancouver.AddLink(0, 4);
	vancouver.AddLink(1, 5);
	vancouver.AddLink(3, 4);
	vancouver.AddLink(3, 14);
	vancouver.AddLink(5, 6);
	vancouver.AddLink(5, 14);
	vancouver.AddLink(6, 13);
	vancouver.AddLink(7, 8);
	vancouver.AddLink(9, 11);
	vancouver.AddLink(10, 11);
	vancouver.AddLink(10, 12);
	vancouver.AddLink(12, 13);
	vancouver.PrintGraph();

	Vector<const std::string*> connections;
	int startIndex = 0;
	int endIndex = 14;
	if (vancouver.GetPathDFS(startIndex, endIndex, connections))
	{
		std::cout << "there is a path!\n";
		for (int i = connections.Size() - 1; i >= 0; --i)
		{
			std::cout << (*connections[i]) << "->";
		}
		std::cout << "\n";
	}
	connections.Clear();
	if (vancouver.GetPathBFS(startIndex, endIndex, connections))
	{
		std::cout << "there is a path!\n";
		for (int i = connections.Size() - 1; i >= 0; --i)
		{
			std::cout << (*connections[i]) << "->";
		}
		std::cout << "\n";
	}
}

struct Tile
{
	int x = 0;
	int y = 0;

	bool isInPath = false;
	 void Draw() const 
	{
		if (isInPath)
		{
			std::cout << "[0]";
		}
		else
		{
			std::cout << "[ ]";
		}
	}

	friend std::ostream& operator<<(std::ostream& os, const Tile& t)
	{
		os << t.x << "_" << t.y;
		return os;
	}
};

void ClearMap(Vector<Tile>& map)
{
	for (int i = 0; i < map.Size(); ++i)
	{
		map[i].isInPath = false;
	}
}

void DrawMap(int width, int height, const Vector<Tile>& tileMap)
{
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			int index = x + (y * width);
			tileMap[index].Draw();
		}
		std::cout << "\n";
	}
	std::cout << "\n";
}

void Exercise3()
{
	Vector<Tile> tileMap;
	Graph<Tile> mapGraph;

	int width = 10;
	int height = 10;
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			Tile tile;
			tile.x = x;
			tile.y = y;
			tileMap.PushBack(tile);
		}
	}

	for (int i = 0; i < tileMap.Size(); ++i)
	{
		mapGraph.AddItem(&tileMap[i]);
	}
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			int index = x + (y * width);
			if (x + 1 < width)
			{
				int rightIndex = x + 1 + (y * width);
				mapGraph.AddLink(index, rightIndex);
			}
			if (y + 1 < height)
			{
				int downIndex = x + (y + 1) * width;
				mapGraph.AddLink(index, downIndex);
			}
		}
	}

	DrawMap(width, height, tileMap);
	int sX = 0;
	int sY = 0;
	int eX = 0;
	int eY = 0;

	Vector<const Tile*> path;
	int start = sX + (sY * width);
	int end = eX + (eY * width);

	system("cls");
	mapGraph.GetPathDFS(start, end, path);
	for (int i = 0; i < path.Size(); ++i)
	{
		int index = path[i]->x + (path[i]->y * width);
		tileMap[index].isInPath = true;
	}
	DrawMap(width, height, tileMap);
	ClearMap(tileMap);
	path.Clear();

	mapGraph.GetPathBFS(start, end, path);
	for (int i = 0; i < path.Size(); ++i)
	{
		int index = path[i]->x + (path[i]->y * width);
		tileMap[index].isInPath = true;
	}
	DrawMap(width, height, tileMap);
	ClearMap(tileMap);
}

int main()
{
	Exercise3();
}

