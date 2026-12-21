/*
test_riders.cpp
Author: oo22aem
Created: 29/12/2025
Updated: 29/12/2025
*/

#include <cassert>
#include <cmath>
#include <iostream>

#include "bicycle_rider.h"
#include "moped_rider.h"

static bool approx(double a, double b, double eps = 1e-6)
{
    return std::fabs(a - b) < eps;
}

int main()
{
    // --- Bicycle rider basic behaviour ---
    Bicycle_Rider bike("Sue", 10.0, 20.0); // 10 mph, max 20 miles/day

    // At start of day
    assert(approx(bike.getAvailableTime(), 0.0));
    assert(approx(bike.getTotalDistanceToday(), 0.0));

    // Can deliver 5 miles (round trip = 10) within 20
    assert(bike.canDeliver(5.0) == true);

    bike.updateAfterDelivery(5.0);
    // Round trip distance = 10 miles
    assert(approx(bike.getTotalDistanceToday(), 10.0));
    // Time = (10 miles / 10 mph) * 60 = 60 minutes
    assert(approx(bike.getAvailableTime(), 60.0));

    // Next delivery: 6 miles => 12 miles round trip, would total 22 > 20
    assert(bike.canDeliver(6.0) == false);

    // Reset for new day
    bike.resetForNewDay();
    assert(approx(bike.getAvailableTime(), 0.0));
    assert(approx(bike.getTotalDistanceToday(), 0.0));

    // --- Moped rider behaviour ---
    Moped_Rider moped("Anne", 20.0); // 20 mph
    assert(moped.canDeliver(100.0) == true); // always true

    moped.updateAfterDelivery(10.0); // 20 miles round trip
    // Time = (20 / 20) * 60 = 60 mins
    assert(approx(moped.getAvailableTime(), 60.0));
    assert(approx(moped.getTotalDistanceToday(), 20.0));

    std::cout << "test_riders: ALL TESTS PASSED\n";
    return 0;
}
