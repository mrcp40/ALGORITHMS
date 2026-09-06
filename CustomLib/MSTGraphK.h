#pragma once

#include "Vector.h"
#include "Global.h"

class DisjointSetUnion
{
public:
	DisjointSetUnion(std::size_t numNodes)
	{
		mParent.Resize(numNodes);
		mRank.Resize(numNodes, 0);
		for (std::size_t i = 0; i < numNodes; ++i)
		{
			mParent[i] = i;
		}
	}
	std::size_t FindParentIndex(std::size_t index)
	{
		if (mParent[index] != index)
		{
			mParent[index] = FindParentIndex(mParent[index]);
		}
		return mParent[index];
	}

	bool UniteEdges(int& from, int& to)
	{
		std::size_t rootFrom = FindParentIndex(from);
		std::size_t rootTo = FindParentIndex(to);
		if (rootFrom == rootTo)
		{
			return false;
		}
		if (mRank[rootFrom] < mRank[rootTo])
		{
			mParent[rootFrom] = rootTo;
			Swap(from, to);
		}
		else if (mRank[rootFrom] > mRank[rootTo])
		{
			mParent[rootTo] = rootFrom;
		}
		else
		{
			mParent[rootTo] = rootFrom;
			++mRank[rootFrom];
		}
		return true;
	}

private:
	Vector<int> mParent;
	Vector<int> mRank;
};

template<typename T, typename W = int>
class MSTGraphK
{
private:
	struct Edge
	{
		int from = -1;
		int to = -1;
		W weight;
	};
	struct Node
	{
		const T* data = nullptr;
	};
public:
	MSTGraphK() {}
	~MSTGraphK()
	{
		Terminate();
	}

	void AddLink(const T* data)
	{
		Node* newNode = new Node();
		newNode->data = data;
		mNodes.PushBack(newNode);
	}
	void AddEdge(std::size_t from, std::size_t to, W weight)
	{
		Edge newEdge = { from, to, weight };
		mEdges.PushBack(newEdge);
	}
	void ObtainMST(Vector<const T*>& mst, Vector<const T*>& links, W& totalWeight)
	{
		std::size_t numNodes = mNodes.Size();
		std::size_t numProcessed = 0;

		links.Resize(numNodes, nullptr);
		DisjointSetUnion dsu(numNodes);

		IntroSort(mEdges.Begin(), mEdges.End(),
			[](const Edge& a, const Edge& b)
			{
				return a.weight < b.weight;
			});

		for (std::size_t i = 0; i < mEdges.Size(); ++i)
		{
			Edge& edge = mEdges[i];
			if (dsu.UniteEdges(edge.from, edge.to))
			{
				totalWeight += edge.weight;
				if (numProcessed == 0)
				{
					mst.PushBack(mNodes[edge.from]->data);
				}
				mst.PushBack(mNodes[edge.to]->data);
				links[edge.to] = mNodes[edge.from]->data;
				++numProcessed;
				if (numProcessed == numNodes - 1)
				{
					break;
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
		mEdges.Clear();
	}
private:
	Vector<Node*> mNodes;
	Vector<Edge> mEdges;
};