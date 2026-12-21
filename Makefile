# DeliverEats Makefile
# Author: oo22aem
# Created: 25/11/2025
# Updated: 29/12/2025

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
INCLUDES = -Iinclude

APP      = deliver_eats

SRC      = src/main.cpp src/delivery_rider.cpp src/bicycle_rider.cpp src/moped_rider.cpp
OBJ      = $(SRC:.cpp=.o)

TEST_RIDERS = tests/test_riders
TEST_QUEUE  = tests/test_queue

.PHONY: all clean test docs

all: $(APP)

$(APP): $(OBJ)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

test: $(TEST_RIDERS) $(TEST_QUEUE)
	./$(TEST_RIDERS)
	./$(TEST_QUEUE)

$(TEST_RIDERS): tests/test_riders.cpp src/delivery_rider.cpp src/bicycle_rider.cpp src/moped_rider.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

$(TEST_QUEUE): tests/test_queue.cpp src/delivery_rider.cpp src/bicycle_rider.cpp src/moped_rider.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $^ -o $@

docs:
	doxygen Doxyfile

clean:
	rm -f $(OBJ) $(TEST_RIDERS) $(TEST_QUEUE)
	@if [ -f "$(APP)" ]; then rm -f "$(APP)"; fi
