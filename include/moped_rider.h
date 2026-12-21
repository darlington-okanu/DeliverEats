/*
moped_rider.h
Author: oo22aem
Created: 25/11/2025
Updated: 29/12/2025
*/

#ifndef MOPED_RIDER_H
#define MOPED_RIDER_H

#include "delivery_rider.h"

/**
 * @brief Moped delivery rider.
 *
 * Moped riders do not have a daily mileage limit and can always
 * accept delivery requests in this system.
 */
class Moped_Rider : public Delivery_Rider
{
public:
    /**
     * @brief Construct a new Moped_Rider.
     *
     * @param name Rider name.
     * @param speed Speed in miles per hour.
     */
    Moped_Rider(const std::string &name,
                double speed);

    /**
     * @brief Check whether the moped rider can accept a delivery.
     *
     * Mopeds can always accept deliveries in this model.
     *
     * @param distance One-way delivery distance in miles.
     * @return Always true.
     */
    bool canDeliver(double distance) const override;

    /**
     * @brief Update moped rider state after completing a delivery.
     *
     * Updates the rider's available time and total distance travelled.
     *
     * @param distance One-way delivery distance in miles.
     */
    void updateAfterDelivery(double distance) override;
};

#endif
