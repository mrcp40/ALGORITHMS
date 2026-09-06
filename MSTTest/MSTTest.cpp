#include <MSTGraph.h>
#include <MSTGraphK.h>
#include <iostream>

void E1()
{
	Vector<std::string> letters;
	letters.PushBack("A");
	letters.PushBack("B");
	letters.PushBack("C");
	letters.PushBack("D");
	letters.PushBack("E");

	MTSGraph<std::string, int> mstGraph;
	for (std::size_t i = 0; i < letters.Size(); ++i)
	{
		mstGraph.AddItem(&letters[i]);
	}

	mstGraph.AddLink(0, 1, 9);
	mstGraph.AddLink(0, 2, 5);
	mstGraph.AddLink(0, 3, 2);
	mstGraph.AddLink(1, 3, 6);
	mstGraph.AddLink(1, 4, 5);
	mstGraph.AddLink(2, 3, 4);
	mstGraph.AddLink(2, 4, 5);
	mstGraph.AddLink(3, 4, 4);

	Vector<const std::string*> mst;
	Vector<const std::string*> links;
	int totalWeight = 0;
	mstGraph.ObtainMst(0, mst, links, totalWeight);
	for (std::size_t i = 0; i < mst.Size(); ++i)
	{
		std::cout << *mst[i] << " ";
	}
	std::cout << "\n";
	std::cout << "Links:\n";
	for (std::size_t i = 0; i < links.Size(); ++i)
	{
		if (links[i] != nullptr)
		{
			std::cout << letters[i] << "-" << *links[i] << "\n";
		}
	}
	std::cout << "Total Weight: " << totalWeight << "\n";
}

void E2()
{
	Vector<std::string> letters;
	letters.PushBack("A");
	letters.PushBack("B");
	letters.PushBack("C");
	letters.PushBack("D");
	letters.PushBack("E");

	MSTGraphK<std::string, int> mstGraph;
	for (std::size_t i = 0; i < letters.Size(); ++i)
	{
		mstGraph.AddLink(&letters[i]);
	}

	mstGraph.AddEdge(0, 1, 9);
	mstGraph.AddEdge(0, 2, 5);
	mstGraph.AddEdge(0, 3, 2);
	mstGraph.AddEdge(1, 3, 6);
	mstGraph.AddEdge(1, 4, 5);
	mstGraph.AddEdge(2, 3, 4);
	mstGraph.AddEdge(2, 4, 5);
	mstGraph.AddEdge(3, 4, 4);

	Vector<const std::string*> mst;
	Vector<const std::string*> links;
	int totalWeight = 0;
	mstGraph.ObtainMST(mst, links, totalWeight);

	for (std::size_t i = 0; i < mst.Size(); ++i)
	{
		std::cout << *mst[i] << " ";
	}
	std::cout << "\n";
	std::cout << "Links:\n";
	for (std::size_t i = 0; i < links.Size(); ++i)
	{
		if (links[i] != nullptr)
		{
			std::cout << letters[i] << "-" << *links[i] << "\n";
		}
	}
	std::cout << "Total Weight: " << totalWeight << "\n";
}

int main()
{
	E2();
}
