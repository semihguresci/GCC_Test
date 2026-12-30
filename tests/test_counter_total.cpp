#include <array>
#include <cstdint>
#include <limits>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

#include "counter_total.hpp"
#include "gtest_common.hpp"

namespace
{
constexpr auto MAX_READING = std::numeric_limits<std::uint32_t>::max();

void check_total(const std::vector<std::uint32_t>& samples, int bits, long long expected)
{
  SCOPED_TRACE(bits);
  EXPECT_EQ(counter_total::counter_total(samples, bits), expected);
  EXPECT_EQ(counter_total::counter_total_bitmask(samples, bits), expected);
  EXPECT_EQ(counter_total::counter_total_span(samples, static_cast<unsigned>(bits)),
            static_cast<std::uint64_t>(expected));
}

TEST(CounterTotal, EmptyReadings)
{
  check_total({}, 8, 0);
}

TEST(CounterTotal, SingleReading)
{
  check_total({MAX_READING}, 32, 0);
}

TEST(CounterTotal, EqualReadingsMeanNoEvents)
{
  check_total({97, 97, 97}, 7, 0);
}

TEST(CounterTotal, StartsAtNonzeroReading)
{
  check_total({12, 14, 14, 23, 31}, 5, 19);
}

TEST(CounterTotal, MaximumToZeroIsOneEvent)
{
  check_total({255, 0}, 8, 1);
}

TEST(CounterTotal, MultipleWrapsWithRepeatedReadings)
{
  // 3-bit counter, successive increments are 4, 0, 5, 2, 5, 4.
  check_total({6, 2, 2, 7, 1, 6, 2}, 3, 20);
}

TEST(CounterTotal, OneBitCounter)
{
  check_total({1, 0, 0, 1, 0, 1}, 1, 4);
}

TEST(CounterTotal, WrapAt31Bits)
{
  check_total({0x7ffffffeU, 1, 4}, 31, 6);
}

TEST(CounterTotal, FullWidthWrapAndWideTotal)
{
  check_total({0, MAX_READING, 0, 1}, 32, 4294967297LL);
}

TEST(CounterTotal, MaximumSampleCountAndDelta)
{
  // Decreasing by one represents 2^32 - 1 events per interval.
  std::vector<std::uint32_t> samples(200000);
  for (std::size_t i = 0; i < samples.size(); ++i)
  {
    samples[i] = MAX_READING - static_cast<std::uint32_t>(i);
  }
  check_total(samples, 32, 199999LL * MAX_READING);
}

TEST(CounterTotal, KnownEventCountsAtEveryBitWidth)
{
  // Keep failures reproducible across runs.
  std::seed_seq seed{42, 17, 91};
  std::mt19937 rng(seed);
  for (int bits = 1; bits <= 32; ++bits)
  {
    const auto modulus = static_cast<long long>(1ULL << static_cast<unsigned>(bits));
    // Simulate events forward so the oracle never decodes a wrapped delta.
    const long long start = modulus - 1;
    long long events      = 0;
    std::vector<std::uint32_t> samples{static_cast<std::uint32_t>(start)};
    for (int i = 0; i < 256; ++i)
    {
      events += static_cast<long long>(rng()) % modulus;
      samples.push_back(static_cast<std::uint32_t>((start + events) % modulus));
    }
    check_total(samples, bits, events);
  }
}

TEST(CounterTotal, SpanAcceptsArrayAndSubrange)
{
  constexpr std::array<std::uint32_t, 5> SAMPLES{10, 14, 1, 3, 5};
  EXPECT_EQ(counter_total::counter_total_span(SAMPLES, 4), 11U);
  EXPECT_EQ(counter_total::counter_total_span(std::span{SAMPLES}.subspan(1, 3), 4), 5U);
}

TEST(CounterTotal, RejectsInvalidBitWidths)
{
  for (int bits : {-1, 0, 33, 64})
  {
    EXPECT_THROW(counter_total::counter_total({}, bits), std::invalid_argument);
    EXPECT_THROW(counter_total::counter_total_bitmask({}, bits), std::invalid_argument);
    EXPECT_THROW((void) counter_total::counter_total_span({}, static_cast<unsigned>(bits)), std::invalid_argument);
  }
}
} // namespace
