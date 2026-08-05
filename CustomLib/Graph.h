#pragma once
#include <iostream>
#include "Stack.h"
#include "Queue.h"

template<typename T>
class Graph
{
private:
	struct Node
	{
		const T* data = nullptr;
		bool isVisited = false;
		Node* parent = nullptr;
		Vector<int> edges;
	};

public:
	Graph()
	{
	}
	~Graph()
	{
		Terminate();
	}

	int AddItem(const T* data)
	{
		Node* newNode = new Node();
		newNode->data = data;
		mNodes.PushBack(newNode);
		return mNodes.Size() - 1;
	}

	void AddLink(std::size_t a, std::size_t b, bool bothWay = true)
	{
		if (a >= mNodes.Size() || b >= mNodes.Size()||a==b)
		{
			return;
		}
		mNodes[a]->edges.PushBack(b);
		if (bothWay)
		{
			mNodes[b]->edges.PushBack(a);
		}
	}

	void GetAllConnectionsDFS(int startIndex, Vector<const T*>& connections)
	{
		Reset();

		Stack<Node*> stack;
		stack.Push(mNodes[startIndex]);
		while (!stack.Empty())
		{
			Node* node = stack.Top();
			stack.Pop();
			if (!node->isVisited)
			{
				node->isVisited = true;
				connections.PushBack(node->data);
				for (std::size_t i = 0; i < node->edges.Size(); ++i)
				{
					int edgeIndex = node->edges[i];
					Node* edgeNode = mNodes[edgeIndex];
					if (!edgeNode->isVisited)
					{
						stack.Push(edgeNode);
					}
				}
			}
		}
	}

	void GetAllConnectionsBFS(int startIndex, Vector<const T*>& connections)
	{
		Reset();

		Queue<Node*> queue;
		queue.Enqueue(mNodes[startIndex]);
		while (!queue.Empty())
		{
			Node* node = queue.Front();
			queue.Dequeue();
			if (!node->isVisited)
			{
				node->isVisited = true;
				connections.PushBack(node->data);
				for (std::size_t i = 0; i < node->edges.Size(); ++i)
				{
					int edgeIndex = node->edges[i];
					Node* edgeNode = mNodes[edgeIndex];
					if (!edgeNode->isVisited)
					{
						queue.Enqueue(edgeNode);
					}
				}
			}
		}
	}

	bool GetPathDFS(int startIndex, int endIndex, Vector<const T*>& path)
	{
		Reset();	

		bool pathFound = false;
		Node* startNode = mNodes[startIndex];
		Node* endNode = mNodes[endIndex];
		Stack<Node*> stack;
		stack.Push(startNode);
		while (!stack.Empty())
		{
			Node* node = stack.Top();
			stack.Pop();
			if (!node->isVisited)
			{
				node->isVisited = true;
				if (node == endNode)
				{
					pathFound = true;
					break;
				}
				for (std::size_t i = 0; i < node->edges.Size(); ++i)
				{
					int edgeIndex = node->edges[i];
					Node* edgeNode = mNodes[edgeIndex];
					if (!edgeNode->isVisited)
					{
						edgeNode->parent = node;
						stack.Push(edgeNode);
					}
				}
			}
		}
		if (pathFound)
		{
			Node* pathNode = endNode;
			while (pathNode != nullptr)
			{
				path.PushBack(pathNode->data);
				pathNode = pathNode->parent;
			}
		}
		return pathFound;

	}

	bool GetPathBFS(int startIndex, int endIndex, Vector<const T*>& path)
	{
		Reset();
		bool pathFound = false;
		Node* startNode = mNodes[startIndex];
		Node* endNode = mNodes[endIndex];
		Queue<Node*> queue;
		queue.Enqueue(startNode);
		while (!queue.Empty())
		{
			Node* node = queue.Front();
			queue.Dequeue();
			if (!node->isVisited)
			{
				node->isVisited = true;
				if (node == endNode)
				{
					pathFound = true;
					break;
				}
				for (std::size_t i = 0; i < node->edges.Size(); ++i)
				{
					int edgeIndex = node->edges[i];
					Node* edgeNode = mNodes[edgeIndex];
					if (!edgeNode->isVisited)
					{
						edgeNode->parent = node;
						queue.Enqueue(edgeNode);
					}
				}
			}
		}
		if (pathFound)
		{
			Node* pathNode = endNode;
			while (pathNode != nullptr)
			{
				path.PushBack(pathNode->data);
				pathNode = pathNode->parent;
			}
		}
		return pathFound;
	}

	void PrintGraph()
	{
		std::cout << "========== Printing Graph ==========\n";
		for (std::size_t i = 0; i < mNodes.Size(); ++i)
		{
			std::cout << (*mNodes[i]->data) << ":";
			for (std::size_t j = 0; j < mNodes[i]->edges.Size(); ++j)
			{
				int edgeNodeIndex = mNodes[i]->edges[j];
				std::cout << (*mNodes[edgeNodeIndex]->data) << " ";
			}
			std::cout << "\n";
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
			mNodes[i]->parent = nullptr;
		}
	}

	Vector<Node*> mNodes;
};