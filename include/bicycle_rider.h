/*
bicycle_rider.h
Author: oo22aem
Created: 25/11/2025
Updated: 29/12/2025
*/

#ifndef BICYCLE_RIDER_H
#define BICYCLE_RIDER_H

#include "delivery_rider.h"

/**
 * @brief Bicycle delivery rider.
 *
 * Bicycle riders have a maximum distance they can cycle per day.
 * This limit includes the round-trip distance for each delivery.
 */
class Bicycle_Rider : public Delivery_Rider
{
private:
    double max_miles_per_day;

public:
    /**
     * @brief Construct a Bicycle_Rider.
     *
     * @param name Rider name
     * @param speed Cycling speed in miles per hour
     * @param max_miles Maximum miles the rider can cycle per day
     */
    Bicycle_Rider(const std::string &name,
                  double speed,
                  double max_miles);

    /**
     * @brief Check if the rider can deliver the given distance.
     *
     * Bicycle riders cannot take deliveries over 2 miles (one-way)
     * and cannot exceed their daily mileage limit.
     *
     * @param distance One-way delivery distance in miles
     * @return true if delivery is possible, false otherwise
     */
    bool canDeliver(double distance) const override;

    /**
     * @brief Update rider state after completing a delivery.
     *
     * Updates available time and total distance travelled.
     *
     * @param distance One-way delivery distance in miles
     */
    void updateAfterDelivery(double distance) override;

    /**
     * @brief Get the maximum miles this rider can cycle per day.
     *
     * @return Maximum daily mileage
     */
    double getMaxMilesPerDay() const { return max_miles_per_day; }
};

#endif
