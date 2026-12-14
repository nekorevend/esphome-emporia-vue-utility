#include "doctest.h"
#include "energy_filter.h"

using esphome::emporia_vue_utility::V2EnergyFilter;

TEST_CASE("V2 rejected spikes do not cause phantom import or export") {
  V2EnergyFilter filter;
  float delta, average;
  REQUIRE(filter.update(10000, delta, average));
  CHECK(delta == 0);

  CHECK_FALSE(filter.update(15000, delta, average));
  REQUIRE(filter.update(10001, delta, average));
  CHECK(delta == 1);

  CHECK_FALSE(filter.update(5000, delta, average));
  REQUIRE(filter.update(10000, delta, average));
  CHECK(delta == -1);
}

TEST_CASE("V2 sustained baseline change does not count as energy") {
  V2EnergyFilter filter;
  float delta, average;
  REQUIRE(filter.update(10000, delta, average));
  for (int i = 1; i < MAX_WH_REJECTS; ++i) {
    CHECK_FALSE(filter.update(100, delta, average));
    CHECK(average == 10000);
  }
  REQUIRE(filter.update(100, delta, average));
  CHECK(delta == 0);
  REQUIRE(filter.update(103, delta, average));
  CHECK(delta == 3);
}
