#include <iostream>
#include <Global.h>
#include <UnorderedMap.h>

void Exercise1()
{
    Vector<int> numbersBubble;
    Vector<int> numbersSelect;
    for (int i = 0; i < 10; ++i)
    {
        int value = (rand() % 200) + 1;
        numbersBubble.PushBack(value);
        numbersSelect.PushBack(value);
    }
    BubbleSort(numbersBubble);
    SelectionSort(numbersSelect);
}

void Exercise2()
{
    UnorderedMap<std::size_t, int> mapTest;
    for (std::size_t i = 1; i <= 20; ++i)
    {
        mapTest.Insert(i, rand() % 1000);
    }

    int outValue = 0;
    if (mapTest.Find(15, outValue))
    {
        std::cout << "Map has key 15: " << outValue << "\n";
    }
    else
    {
        std::cout << "Map does not have key 15\n";
    }
    if (mapTest.Remove(10))
    {
        std::cout << "removed key 10\n";
    }
    else
    {
        std::cout << "failed to remove key 10\n";
    }

    mapTest[35] = 2;
    std::cout << "Map value 35: " << mapTest[35] << "\n";
    std::cout << "Map value 40: " << mapTest[40] << "\n";
    mapTest.Clear();

}

void Exercise3()
{
    UnorderedMap<std::string, int> myCarPrice;
    myCarPrice.Insert("Ford", 50);
    myCarPrice.Insert("Honda", 35000);
    myCarPrice.Insert("Dodge", 50000);
    myCarPrice.Insert("bmw", 80000);
    myCarPrice["KIA"] = 14000;
}

int main()
{
    Exercise2();
}
