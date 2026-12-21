/*
test_queue.cpp
Author: oo22aem
Created: 29/12/2025
Updated: 29/12/2025
*/

#include <cassert>
#include <deque>
#include <iostream>
#include <memory>
#include <string>

#include "bicycle_rider.h"
#include "moped_rider.h"
#include "delivery_rider.h"

// Simple helper similar to main.cpp selection logic
static int choose_rider_index(std::deque<std::shared_ptr<Delivery_Rider>>& riders,
                             int request_time,
                             double distance,
                             const std::string& type)
{
    if (type == "Moped")
    {
        for (size_t i = 0; i < riders.size(); i++)
        {
            if (riders[i]->getVehicleType() == "Moped" &&
                riders[i]->getAvailableTime() <= request_time)
            {
                return (int)i;
            }
        }
        return -1;
    }

    // Bicycle order (standard)
    for (size_t i = 0; i < riders.size(); i++)
    {
        if (riders[i]->getAvailableTime() <= request_time &&
            riders[i]->canDeliver(distance))
        {
            return (int)i;
        }
    }

    return -1;
}

int main()
{
    std::deque<std::shared_ptr<Delivery_Rider>> riders;

    riders.push_back(std::make_shared<Moped_Rider>("Anne", 20.0));
    riders.push_back(std::make_shared<Bicycle_Rider>("Sue", 10.0, 20.0));
    riders.push_back(std::make_shared<Moped_Rider>("Jim", 20.0));

    // Make the first rider unavailable until 100 minutes
    riders[0]->setAvailableTime(100.0);

    // Request at 50 mins, type Moped => should pick Jim (index 2), not Anne (busy)
    int idx = choose_rider_index(riders, 50, 3.0, "Moped");
    assert(idx == 2);

    // Update chosen rider and rotate queue
    auto chosen = riders[idx];
    chosen->updateAfterDelivery(3.0);
    riders.erase(riders.begin() + idx);
    riders.push_back(chosen);

    // Now queue order should be: Anne, Sue, Jim
    assert(riders[0]->getName() == "Anne");
    assert(riders[1]->getName() == "Sue");
    assert(riders[2]->getName() == "Jim");

    // Now a bicycle order at time 0 for 5 miles => Sue should be chosen (index 1)
    idx = choose_rider_index(riders, 0, 5.0, "Bicycle");
    assert(idx == 1);

    std::cout << "test_queue: ALL TESTS PASSED\n";
    return 0;
}
