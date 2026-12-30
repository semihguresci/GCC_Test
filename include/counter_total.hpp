/*
Bit manipulation, integer overflow, modular arithmetic, hardware performance counters.
A hardware performance counter increases by one whenever an event occurs. When it reaches its maximum representable value, the next increment resets it to zero.

You are given consecutive readings of this counter and its bit width.

Calculate the total number of events that occurred between the first and last readings.
Constraints
- 1 ≤ bits ≤ 32
- 0 ≤ samples.size() ≤ 200,000
- 0 ≤ samples[i] < 2^bits
- Fewer than \(2^{bits}\) events occur between consecutive readings.
- No external resets occur.

*/

#ifndef COUNTER_TOTAL_HPP
#define COUNTER_TOTAL_HPP

#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace counter_total
{
namespace detail
{
constexpr std::uint64_t modulus(unsigned bits)
{
  if (bits == 0 || bits > 32)
  {
    throw std::invalid_argument("Counter width must be between 1 and 32 bits");
  }
  return std::uint64_t{1} << bits;
}
} // namespace detail

inline long long counter_total(const std::vector<std::uint32_t>& samples, int bits)
{
  const auto modulus = static_cast<long long>(detail::modulus(static_cast<unsigned>(bits)));
  long long total    = 0;

  for (std::size_t i = 1; i < samples.size(); ++i)
  {
    const long long previous = samples[i - 1];
    const long long current  = samples[i];

    long long delta = current - previous;

    if (delta < 0)
    {
      delta += modulus;
    }
    total += delta;
  }
  return total;
}

inline long long counter_total_bitmask(const std::vector<std::uint32_t>& samples, int bits)
{
  const auto mask     = detail::modulus(static_cast<unsigned>(bits)) - 1;
  std::uint64_t total = 0;
  for (std::size_t i = 1; i < samples.size(); ++i)
  {
    std::uint64_t current  = samples[i];
    std::uint64_t previous = samples[i - 1];

    total += (current - previous) & mask;
  }
  return static_cast<long long>(total);
}

// Samples must fit the given width, with fewer than 2^bits events per gap.
// For at most 200,000 samples the total fits comfortably in 64 bits.
[[nodiscard]] constexpr std::uint64_t counter_total_span(std::span<const std::uint32_t> samples, unsigned bits)
{
  const auto mask = static_cast<std::uint32_t>(detail::modulus(bits) - 1);
  if (samples.size() < 2)
  {
    return 0;
  }

  std::uint64_t total = 0;
  auto previous       = samples.front();
  for (const auto current : samples.subspan(1))
  {
    // The low bits of the unsigned difference give the hardware delta.
    const auto delta = static_cast<std::uint32_t>(current - previous);
    total += delta & mask;
    previous = current;
  }
  return total;
}
} // namespace counter_total

#endif // COUNTER_TOTAL_HPP
