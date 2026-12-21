/*
bicycle_rider.cpp
Author: oo22aem
*/

#include "bicycle_rider.h"

Bicycle_Rider::Bicycle_Rider(const std::string &name,
                             double speed,
                             double max_miles)
    : Delivery_Rider(name, "Bicycle", speed)
{
    max_miles_per_day = max_miles;
}

bool Bicycle_Rider::canDeliver(double distance) const
{
    double trip = distance * 2;
    return (getTotalDistanceToday() + trip <= max_miles_per_day);
}

void Bicycle_Rider::updateAfterDelivery(double distance)
{
    double trip = distance * 2;
    double time_taken = (trip / getSpeed()) * 60;

    setAvailableTime(getAvailableTime() + time_taken);
    addDistance(trip);
}
