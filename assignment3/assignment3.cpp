#include <iostream>
#include <cstdlib>
#include <ctime>
#include "PickupManager.h"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    PickupManager manager;

 
    for (int i = 0; i < 100; ++i)
    {
        float x = std::rand() % 100;
        float y = std::rand() % 100;
        float z = std::rand() % 100;
        Vector3 pos(x, y, z);

        PickupType type = static_cast<PickupType>(std::rand() % 6);
        manager.AddItem(type, pos);
    }

   
    Vector3 playerPos(50.0f, 50.0f, 50.0f);
    std::cout << "Player position: (" << playerPos.x << ", " << playerPos.y << ", " << playerPos.z << ")\n";

    std::cout << "\n=== Pickups within attract range (10.0f) ===\n";
    manager.ObtainPickupsInRange(playerPos, 10.0f, Invalid);

    std::cout << "\n=== Health pickups within 50.0f ===\n";
    manager.ObtainPickupsInRange(playerPos, 50.0f, Health);

    std::cout << "\n=== Closest pickup ===\n";
    const Pickup* closest = manager.GetClosestPickup(playerPos);
    if (closest)
    {
        const Vector3& pos = closest->GetPos();
        std::cout << "Closest: " << closest->GetName()
            << " at (" << pos.x << ", " << pos.y << ", " << pos.z << ")\n";
    }
    else
    {
        std::cout << "No pickups found!\n";
    }

    return 0;
}
