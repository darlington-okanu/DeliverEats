# DeliverEats

A C++ simulation of a food-delivery rider operation. DeliverEats reads a day's orders from an input file, assigns them to a pool of bicycle and moped riders, processes the deliveries across multiple days, and writes a daily summary file.

## Design

An inheritance hierarchy models the riders:

```
include/
  delivery_rider.h   abstract base: rider state, timing, delivery logic
  bicycle_rider.h    bicycle rider (slower, lower cost)
  moped_rider.h      moped rider (faster, different limits)
src/
  main.cpp           reads the order file (command-line argument),
                     runs the simulation, writes daily summaries
tests/
  test_riders.cpp    rider behaviour tests
  test_queue.cpp     order queue tests
```

Riders are managed polymorphically (`std::unique_ptr` to the base class) in a queue; order times are parsed from `HH:MM` and each day's results are written to a dated summary file. Screenshots in `screenshots/` show the program and its output running.

## Building and running

```
make
./deliver_eats <orders-file>
make test        # build/run the test programs (see Makefile)
```

API documentation is generated with Doxygen from the included `Doxyfile`.

University coursework project, 2025.
