/*
delivery_rider.h
Author: oo22aem
Created: 25/11/2025
Updated: 29/12/2025
*/

#ifndef DELIVERY_RIDER_H
#define DELIVERY_RIDER_H

#include <string>

/**
 * @brief Base class representing a delivery rider.
 *
 * Stores common rider data and defines a shared interface for
 * different rider types.
 */
class Delivery_Rider
{
protected:
    std::string name;
    std::string vehicle_type;
    double speed;                 // mph
    double available_time;        // minutes from midnight
    double total_distance_today;

public:
    /**
     * @brief Construct a new Delivery_Rider.
     */
    Delivery_Rider(const std::string &name,
                   const std::string &vehicle_type,
                   double speed);

    virtual ~Delivery_Rider() {}

    std::string getName() const { return name; }
    std::string getVehicleType() const { return vehicle_type; }
    double getSpeed() const { return speed; }
    double getAvailableTime() const { return available_time; }
    double getTotalDistanceToday() const { return total_distance_today; }

    void setAvailableTime(double t) { available_time = t; }
    void addDistance(double d) { total_distance_today += d; }

    /**
     * @brief Check whether the rider can accept a delivery.
     */
    virtual bool canDeliver(double distance) const = 0;

    /**
     * @brief Update the rider after completing a delivery.
     */
    virtual void updateAfterDelivery(double distance) = 0;

    /**
     * @brief Reset rider state for a new day.
     */
    void resetForNewDay();
};

#endif
