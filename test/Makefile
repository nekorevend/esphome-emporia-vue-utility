# Host unit tests for the emporia_vue_utility meter reading code.
# Usage: `make -C test` (or `make test`)

CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
INCLUDES := -I ../esphome/components/emporia_vue_utility -I .
BIN := $(CURDIR)/zcltest

.PHONY: test clean
test: $(BIN)
	$(BIN)

SOURCES := test_zcl_meter_reading.cpp test_energy_filter.cpp
HEADERS := $(addprefix ../esphome/components/emporia_vue_utility/,zcl_meter_reading.h energy_filter.h)

$(BIN): $(SOURCES) doctest.h $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(BIN)

clean:
	rm -f $(BIN)
