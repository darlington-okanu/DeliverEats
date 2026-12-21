/*
delivery_rider.cpp
Author: oo22aem
*/

#include "delivery_rider.h"

Delivery_Rider::Delivery_Rider(const std::string &rider_name,
                               const std::string &vehicle,
                               double rider_speed)
{
    name = rider_name;
    vehicle_type = vehicle;
    speed = rider_speed;
    available_time = 0;
    total_distance_today = 0;
}

void Delivery_Rider::resetForNewDay()
{
    available_time = 0;
    total_distance_today = 0;
}
