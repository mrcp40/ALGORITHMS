#pragma once

#include "PriorityQueue.h"


template<typename T, typename W = int>
class MTSGraph
{
private:
	struct Neighbour
	{
		int index = -1;
		W weight;

		bool operator<(const Neighbour& rhs) const { return weight < rhs.weight; }
		bool operator<=(const Neighbour& rhs) const { return weight <= rhs.weight; }
		bool operator==(const Neighbour& rhs) const { return weight == rhs.weight; }
		bool operator>=(const Neighbour& rhs) const { return weight >= rhs.weight; }
		bool operator>(const Neighbour& rhs) const { return weight > rhs.weight; }
	};

	struct Node
	{
		const T* data = nullptr;
		Vector<Neighbour> neighbours;
		W bestWeight;
		bool isVisited = false;
		bool isAdded = false;
	};
public:
	MTSGraph() {}
	~MTSGraph() { Terminate(); }

	std::size_t AddItem(const T* data)
	{
		Node* newNode = new Node();
		newNode->data = data;
		mNodes.PushBack(newNode);
		return mNodes.Size() - 1;
	}
	void AddLink(std::size_t from, std::size_t to, W weight, bool biDirectional = true)
	{
		if (from >= mNodes.Size() || to >= mNodes.Size())
		{
			return;
		}
		Neighbour neighbour = { to,weight };
		mNodes[from]->neighbours.PushBack(neighbour);
		if (biDirectional)
		{
			neighbour.index = from;
			mNodes[to]->neighbours.PushBack(neighbour);
		}
	}

	void ObtainMst(int start, Vector<const T*>& mst, Vector<const T*>& links, W& totalWeight)
	{
		Reset();

		links.Resize(mNodes.Size());
		PriorityQueue<Neighbour, std::greater<Neighbour>> process;
		links[start] = nullptr;
		process.Push({ start,0 });
		while (!process.Empty())
		{
			Neighbour neighbour = process.Top();
			process.Pop();
			Node* node = mNodes[neighbour.index];
			if (!node->isVisited)
			{
				node->isVisited = true;
				totalWeight += neighbour.weight;
				mst.PushBack(node->data);
				for (std::size_t i = 0; i < node->neighbours.Size(); ++i)
				{
					const Neighbour& nextNeighbour = node->neighbours[i];
					Node* nextNode = mNodes[nextNeighbour.index];
					if (!nextNode->isVisited && (!nextNode->isAdded || nextNeighbour.weight < nextNode->bestWeight))
					{
						links[nextNeighbour.index] = node->data;
						nextNode->isAdded = true;
						nextNode->bestWeight = nextNeighbour.weight;
						process.Push(nextNeighbour);
					}
				}
			}
		}
	}

	void Terminate()
	{
		for (std::size_t i = 0; i < mNodes.Size(); ++i)
		{
			delete mNodes[i];
			mNodes[i] = nullptr;
		}
		mNodes.Clear();
	}
private:
	void Reset()
	{
		for (std::size_t i = 0; i < mNodes.Size(); ++i)
		{
			mNodes[i]->isVisited = false;
			mNodes[i]->isAdded = false;
		}
	}
	Vector<Node*> mNodes;
};
