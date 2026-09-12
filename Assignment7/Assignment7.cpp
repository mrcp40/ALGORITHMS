#include <iostream>
#include "City.h"

int main()
{
    City myCity;
    myCity.AddHouse("A", { 20,40 });
    myCity.AddHouse("B", { 50,20 });
    myCity.AddHouse("C", { 90,40 });
    myCity.AddHouse("D", { 60,80 });
    myCity.AddHouse("E", { 30,120 });
    myCity.AddHouse("F", { 100,110 });
    myCity.AddHouse("G", { 150,130 });
    myCity.AddHouse("H", { 160,90 });
    myCity.AddHouse("I", { 140,60 });
    myCity.AddHouse("J", { 180,30 });
    myCity.AddHouse("K", { 200,120 });
    myCity.AddHouse("L", { 220,70 });
    myCity.AddHouse("M", { 240,50 });

    float distance = 0;
    myCity.ConnectAllHouses();


    distance=myCity.GetTotalRoadDistancePrim();
    float cost = distance * 10;
    std::cout << "Cost(Prim): " << cost << "\n";

    distance=myCity.GetTotalRoadDistanceKruskal();
   cost = distance * 10;
    std::cout << "Cost(Kruskal): " << cost << "\n";
}
