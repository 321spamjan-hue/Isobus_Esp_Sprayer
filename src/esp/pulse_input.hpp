#pragma once
// Impulzusbemenet GPIO-megszakítással: darabszám + periódusidő (ritka kerékimpulzushoz is).
#include "sprayer/pulse.hpp"

#include <cstdint>

namespace hw {

class PulseInput {
public:
    bool begin(int gpio, std::uint32_t min_period_us, bool rising_edge = false);
    /// Az előző hívás óta érkezett impulzusok és időadatok (a vezérlő ciklusból hívandó).
    sprayer::PulseSample take();
    std::uint32_t total() const { return total_; }

    // ISR-ből hívva
    void on_edge();

private:
    int gpio_ = -1;
    std::uint32_t min_period_us_ = 0;
    volatile std::uint32_t count_ = 0;
    volatile std::uint32_t total_ = 0;
    volatile std::int64_t last_edge_us_ = 0;
    volatile std::uint32_t last_period_us_ = 0;
    std::uint32_t taken_ = 0;
};

} // namespace hw
