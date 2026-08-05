#pragma once
#include "Vector.h"
#include "KDTree.h"
#include "Pickup.h"
#include <iostream>

class PickupManager
{
public:
    void AddItem(PickupType pickupType, const Vector3& pos)
    {
        mPickups.PushBack(Pickup(pickupType, pos));
        Pickup& pickup = mPickups[mPickups.Size() - 1];
        mTree.AddItem(&pickup.GetPos().x, &pickup);
    }

    const Pickup* GetClosestPickup(const Vector3& pos)
    {
        mTree.BuildTree();
        const void* result = mTree.FindNearest(&pos.x);
        return static_cast<const Pickup*>(result);
    }

    void ObtainPickupsInRange(const Vector3& pos, float range, PickupType pickupType)
    {
        mTree.BuildTree();

        Vector3 minRange(pos.x - range, pos.y - range, pos.z - range);
        Vector3 maxRange(pos.x + range, pos.y + range, pos.z + range);

        Vector<const void*> itemsInRange;

        if (pickupType == Invalid)
        {
            mTree.FindInRange(itemsInRange, &minRange.x, &maxRange.x);
        }
        else
        {
            Pickup::FilterByType filter;
            filter.pickupType = pickupType;
            mTree.FindInRange(itemsInRange, &minRange.x, &maxRange.x, filter);
        }

        for (std::size_t i = 0; i < itemsInRange.Size(); ++i)
        {
            const Pickup* p = static_cast<const Pickup*>(itemsInRange[i]);
            const Vector3& pPos = p->GetPos();
            std::cout << "- " << p->GetName()
                << " at (" << pPos.x << ", " << pPos.y << ", " << pPos.z << ")\n";
        }
    }

private:
    Vector<Pickup> mPickups;
    KDTree<float, 3> mTree;
};