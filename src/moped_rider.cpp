/*
moped_rider.cpp
Author: oo22aem
*/

#include "moped_rider.h"

Moped_Rider::Moped_Rider(const std::string &name,
                         double speed)
    : Delivery_Rider(name, "Moped", speed)
{
}

bool Moped_Rider::canDeliver(double /*distance*/) const
{
    return true; // mopeds always can deliver
}

void Moped_Rider::updateAfterDelivery(double distance)
{
    double trip = distance * 2;
    double time_taken = (trip / getSpeed()) * 60;

    setAvailableTime(getAvailableTime() + time_taken);
    addDistance(trip);
}
