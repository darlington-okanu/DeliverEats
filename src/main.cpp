/*
main.cpp
Author: oo22aem
Created: 25/11/2025
Updated: 29/12/2025
Description:
    DeliverEats system. Reads an input file (command-line argument),
    processes orders across multiple days and writes a daily summary file.
*/
#include <deque>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <iostream>

#include "bicycle_rider.h"
#include "delivery_rider.h"
#include "moped_rider.h"

static int timeToMinutes(const std::string &time_str)
{
    // Expected format HH:MM
    int hours = std::stoi(time_str.substr(0, 2));
    int mins = std::stoi(time_str.substr(3, 2));
    return hours * 60 + mins;
}

static std::string makeOutputFilename(const std::string &date_str)
{
    
    if (date_str.size() < 10)
    {
        return "unknown_date.dat";
    }

    std::string dd = date_str.substr(0, 2);
    std::string mm = date_str.substr(3, 2);
    std::string yyyy = date_str.substr(6, 4);

    return dd + mm + yyyy + ".dat";
}

static std::deque<std::shared_ptr<Delivery_Rider>> buildRiderQueue()
{
    // Must be in spec order at the start of each day.
    std::deque<std::shared_ptr<Delivery_Rider>> riders;

    riders.push_back(std::make_shared<Moped_Rider>("Anne", 32));
    riders.push_back(std::make_shared<Moped_Rider>("Jim", 28));
    riders.push_back(std::make_shared<Bicycle_Rider>("Sue", 4, 23));
    riders.push_back(std::make_shared<Bicycle_Rider>("Bill", 5, 17));
    riders.push_back(std::make_shared<Moped_Rider>("James", 25));
    riders.push_back(std::make_shared<Moped_Rider>("Amy", 24));
    riders.push_back(std::make_shared<Moped_Rider>("Bob", 27));
    riders.push_back(std::make_shared<Bicycle_Rider>("Steve", 3, 21));

    return riders;
}

static void writeDaySummary(const std::string &date_str,
                            int total_deliveries,
                            double total_money,
                            int bicycle_deliveries,
                            double bicycle_money,
                            int moped_deliveries,
                            double moped_money,
                            int missed_orders)
{
    std::string outname = makeOutputFilename(date_str);
    std::ofstream out(outname);

    out << "Date: " << date_str << "\n";
    out << "Total deliveries: " << total_deliveries << "\n";
    out << "Total money taken: " << total_money << "\n";
    out << "Bicycle deliveries: " << bicycle_deliveries << "\n";
    out << "Money taken for bicycle deliveries: " << bicycle_money << "\n";
    out << "Moped deliveries: " << moped_deliveries << "\n";
    out << "Money taken for moped deliveries: " << moped_money << "\n";
    out << "Missed orders: " << missed_orders << "\n";
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: ./deliver_eats <input_file>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open input file.\n";
        return 1;
    }

    // Rider queue (rebuilt at the start of each day)
    std::deque<std::shared_ptr<Delivery_Rider>> riders;

    // Current day tracking
    std::string current_date;
    bool have_day = false;

    // Daily counters
    int total_deliveries = 0;
    int bicycle_deliveries = 0;
    int moped_deliveries = 0;
    int missed_orders = 0;

    double total_money = 0.0;
    double bicycle_money = 0.0;
    double moped_money = 0.0;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        // Date line contains '/'
        if (line.find('/') != std::string::npos)
        {
            // If we already had a day, write the previous day's summary now
            if (have_day)
            {
                writeDaySummary(current_date,
                                total_deliveries,
                                total_money,
                                bicycle_deliveries,
                                bicycle_money,
                                moped_deliveries,
                                moped_money,
                                missed_orders);
            }

            // Start new day
            current_date = line;
            have_day = true;

            riders = buildRiderQueue();
            for (auto &r : riders)
            {
                r->resetForNewDay();
            }

            // Reset counters
            total_deliveries = 0;
            bicycle_deliveries = 0;
            moped_deliveries = 0;
            missed_orders = 0;

            total_money = 0.0;
            bicycle_money = 0.0;
            moped_money = 0.0;

            continue;
        }

        // Order line: HH:MM distance Priority|Standard
        std::stringstream ss(line);
        std::string time_str;
        double distance = 0.0;
        std::string service;

        ss >> time_str >> distance >> service;

        if (time_str.size() != 5 || time_str[2] != ':')
        {
            // Skip bad line but count as missed (validation behaviour)
            missed_orders++;
            continue;
        }

        if (service != "Priority" && service != "Standard")
        {
            missed_orders++;
            continue;
        }

        int request_time = timeToMinutes(time_str);
        bool is_priority = (service == "Priority");
        double price = is_priority ? 3.0 : 2.0;

        // Find the first suitable rider in queue without changing the order
        bool assigned = false;

        for (std::size_t i = 0; i < riders.size(); ++i)
        {
            std::shared_ptr<Delivery_Rider> r = riders[i];

            // Priority must be moped
            if (is_priority && r->getVehicleType() != "Moped")
            {
                continue;
            }

            // Must be available at request time
            if (r->getAvailableTime() > request_time)
            {
                continue;
            }

            // Must satisfy rider constraints (e.g., bicycle distance rules, daily limit)
            if (!r->canDeliver(distance))
            {
                continue;
            }

            // Assign order to this rider
            // Remove them from their position in the queue
            riders.erase(riders.begin() + static_cast<std::ptrdiff_t>(i));

            // Ensure they "start" this delivery at the request time
            r->setAvailableTime(request_time);

            // Update rider after completing delivery (adds travel time + miles)
            r->updateAfterDelivery(distance);

            // Update counters
            assigned = true;
            total_deliveries++;
            total_money += price;

            if (r->getVehicleType() == "Bicycle")
            {
                bicycle_deliveries++;
                bicycle_money += price;

                // Bicycle riders who hit their max miles should not rejoin until next day.
                // NOTE: This requires Bicycle_Rider to have:
                // double getMaxMilesPerDay() const;
                auto bike = std::dynamic_pointer_cast<Bicycle_Rider>(r);
                if (bike && bike->getTotalDistanceToday() >= bike->getMaxMilesPerDay())
                {
                    // do not rejoin queue today
                }
                else
                {
                    riders.push_back(r);
                }
            }
            else
            {
                moped_deliveries++;
                moped_money += price;
                riders.push_back(r);
            }

            break;
        }

        if (!assigned)
        {
            missed_orders++;
        }
    }

    // Write summary for the final day (if any)
    if (have_day)
    {
        writeDaySummary(current_date,
                        total_deliveries,
                        total_money,
                        bicycle_deliveries,
                        bicycle_money,
                        moped_deliveries,
                        moped_money,
                        missed_orders);
    }

    return 0;
}
