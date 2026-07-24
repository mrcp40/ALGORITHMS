#include <iostream>
#include<Array.h>
#include<Vector.h>
#include<PriorityQueue.h>

int main()
{
    Array<int, 20> arrNumbers;
    Vector<int> vecNumbers;
    PriorityQueue<int,std::greater<int>> pqNumbers;

    for (int i = 0; i < 20; ++i)
    {
        arrNumbers[i] = (rand() % 100) + 1;
        vecNumbers.PushBack((rand() % 100) + 1);
        int value = (rand() % 100) + 1;
        pqNumbers.Push(value);
    }

    std::cout << "Iterator through Array\n";
    for (Array<int, 20>::Iterator it = arrNumbers.Begin();it != arrNumbers.End(); ++it)
    {
        std::cout << (*it) << " ";
    }
    std::cout << "\n\n";

    std::cout << "Iterator through Vector\n";
    for (Vector<int>::Iterator it = vecNumbers.Begin(); it != vecNumbers.End(); ++it)
    {
        std::cout << (*it) << " ";
    }
    std::cout << "\n\n";

    while (!pqNumbers.Empty())
    {
        std::cout << pqNumbers.Top() << " ";
        pqNumbers.Pop();
    }
    std::cout << "\n\n";
}


