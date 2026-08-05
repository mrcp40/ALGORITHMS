#pragma once
#include <string>
#include "Vector3.h"

enum PickupType
{
    Invalid,
    Health,
    WeaponAmmo,
    Coins,
    Upgrade,
    SpecialItem
};

inline const char* TypeToString(PickupType type)
{
    static const char* names[] = {
        "Invalid",
        "Health",
        "WeaponAmmo",
        "Coins",
        "Upgrade",
        "SpecialItem",
    };
    return names[static_cast<int>(type)];
}

class Pickup
{
public:
    Pickup()
    { }

    Pickup(PickupType pickupType, const Vector3& pos)
    {
        mType = pickupType;
        mPosition = pos;
        mName = TypeToString(pickupType);
    }

    const Vector3& GetPos() const
    {
        return mPosition;
    }

    const std::string& GetName() const
    {
        return mName;
    }

    PickupType GetType() const
    {
        return mType;
    }

    struct FilterByType
    {
        PickupType pickupType;
        bool operator()(const void* data) const
        {
            const Pickup* pickup = static_cast<const Pickup*>(data);
            return pickup->mType == pickupType;
        }
    };

private:
    PickupType mType;
    std::string mName;
    Vector3 mPosition;
};