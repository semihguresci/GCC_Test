#ifndef COUNTERTOTAL_HPP
#define COUNTERTOTAL_HPP

#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace CounterTotal{
    inline long long counter_total(const std::vector<std::uint32_t>& samples, int bits){
        const long long modulus = 1LL << bits;
        long long total = 0;

        for(std::size_t i = 1; i<samples.size(); ++i){
            const long long previous = samples[i-1];
            const long long current = samples[i];

            long long delta = current - previous;

            if(delta<0){
                delta+=modulus;
            }
            total+=delta;
        }
        return total;
    }

    inline long long counter_total_bitmask(const std::vector<std::uint32_t>& samples, int bits){

        const std::uint64_t mask = (1ULL<<bits)-1;
        std::uint64_t total = 0;
        for(std::size_t i = 1; i<samples.size();++i){

            std::uint64_t current= samples[i];
            std::uint64_t previous = samples[i-1];

            total += (current -previous)& mask;
        }
        return static_cast<long long>(total);
    }

    // Samples must fit the given width, with fewer than 2^bits events per gap.
    // For at most 200,000 samples the total fits comfortably in 64 bits.
    [[nodiscard]] constexpr std::uint64_t counter_total_span(
        std::span<const std::uint32_t> samples, unsigned bits) {
        if (bits == 0 || bits > 32) {
            throw std::invalid_argument("Counter width must be between 1 and 32 bits");
        }
        if (samples.size() < 2) {
            return 0;
        }

        // Shift a 64-bit value so that a full-width 32-bit counter is safe.
        const auto mask = static_cast<std::uint32_t>((std::uint64_t{1} << bits) - 1);
        std::uint64_t total = 0;
        auto previous = samples.front();
        for (const auto current : samples.subspan(1)) {
            // The low bits of the unsigned difference give the hardware delta.
            const auto delta = static_cast<std::uint32_t>(current - previous);
            total += delta & mask;
            previous = current;
        }
        return total;
    }
}

#endif //COUNTERTOTAL_HPP
