// Arrays&Vectors.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include<Array.h>
#include<Vector.h>

void TestArray()
{
    Array<int, 10> arr = 0;
    for (int i = 0; i < arr.Size(); ++i)
    {
        std::cout << arr[i] << "\n";
    }
    for (int i = 0; i < arr.Size(); ++i)
    {
        arr[i] = rand() % 10;
    }
    Array<int, 10> arr2;
    arr2 = arr;
    for (int i = 0; i < arr2.Size(); ++i)
    {
        std::cout << arr2[i] << "\n";
    }
}


int main()
{
    Vector<int> vec;
    std::cout << vec.Size() << "\n";
    std::cout << vec.Capacity() << "\n";

    vec.PushBack(1);
   
    
}


