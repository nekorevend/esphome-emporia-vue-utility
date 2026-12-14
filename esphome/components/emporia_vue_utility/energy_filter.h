#pragma once

#include <cmath>
#include <cstdint>

// How much the watt-hours consumed value can change between samples.
// Values that change by more than this over the avg value across the
// previous 5 samples will be discarded.
#define MAX_WH_CHANGE 2000

// How many samples to average the watt-hours value over.
#define MAX_WH_CHANGE_ARY 5

// After this many consecutive rejected readings, assume the meter's cumulative
// baseline genuinely changed (outage, reboot, or counter rollover) and re-sync
// the moving-average filter to the current reading instead of ignoring it.
#define MAX_WH_REJECTS MAX_WH_CHANGE_ARY

namespace esphome {
namespace emporia_vue_utility {

class V2EnergyFilter {
 public:
  bool update(float wh, float &delta, float &average) {
    average = 0;
    for (float value : history_) average += value / MAX_WH_CHANGE_ARY;

    // A rejected sample must not become the reference for the next delta.
    if (!seeded_ || std::abs(wh - average) > MAX_WH_CHANGE) {
      if (seeded_ && ++rejects_ < MAX_WH_REJECTS) return false;

      // On startup or a sustained baseline change, the jump is not energy.
      for (float &value : history_) value = wh;
      seeded_ = true;
      delta = 0;
    } else {
      delta = wh - history_[pos_];
      pos_ = (pos_ + 1) % MAX_WH_CHANGE_ARY;
      history_[pos_] = wh;
    }
    rejects_ = 0;
    return true;
  }

 private:
  float history_[MAX_WH_CHANGE_ARY]{};
  uint8_t pos_ = 0;
  uint8_t rejects_ = 0;
  bool seeded_ = false;
};

}  // namespace emporia_vue_utility
}  // namespace esphome
