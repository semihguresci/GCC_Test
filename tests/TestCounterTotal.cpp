#include "CounterTotal.hpp"
#include "GTestCommon.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

namespace {
constexpr auto kMax = std::numeric_limits<std::uint32_t>::max();

void CheckTotal(const std::vector<std::uint32_t>& samples, int bits,
                long long expected) {
  SCOPED_TRACE(bits);
  EXPECT_EQ(CounterTotal::counter_total(samples, bits), expected);
  EXPECT_EQ(CounterTotal::counter_total_bitmask(samples, bits), expected);
  EXPECT_EQ(CounterTotal::counter_total_span(samples, static_cast<unsigned>(bits)),
            static_cast<std::uint64_t>(expected));
}

TEST(CounterTotal, EmptyReadings) { CheckTotal({}, 8, 0); }

TEST(CounterTotal, SingleReading) { CheckTotal({kMax}, 32, 0); }

TEST(CounterTotal, EqualReadingsMeanNoEvents) {
  CheckTotal({97, 97, 97}, 7, 0);
}

TEST(CounterTotal, StartsAtNonzeroReading) {
  CheckTotal({12, 14, 14, 23, 31}, 5, 19);
}

TEST(CounterTotal, MaximumToZeroIsOneEvent) {
  CheckTotal({255, 0}, 8, 1);
}

TEST(CounterTotal, MultipleWrapsWithRepeatedReadings) {
  // 3-bit counter, successive increments are 4, 0, 5, 2, 5, 4.
  CheckTotal({6, 2, 2, 7, 1, 6, 2}, 3, 20);
}

TEST(CounterTotal, OneBitCounter) {
  CheckTotal({1, 0, 0, 1, 0, 1}, 1, 4);
}

TEST(CounterTotal, WrapAt31Bits) {
  CheckTotal({0x7ffffffeu, 1, 4}, 31, 6);
}

TEST(CounterTotal, FullWidthWrapAndWideTotal) {
  CheckTotal({0, kMax, 0, 1}, 32, (1LL << 32) + 1);
}

TEST(CounterTotal, MaximumSampleCountAndDelta) {
  // Decreasing by one represents 2^32 - 1 events per interval.
  std::vector<std::uint32_t> samples(200000);
  for (std::size_t i = 0; i < samples.size(); ++i) {
    samples[i] = kMax - static_cast<std::uint32_t>(i);
  }
  CheckTotal(samples, 32, 199999LL * kMax);
}

TEST(CounterTotal, KnownEventCountsAtEveryBitWidth) {
  std::mt19937 rng(42);
  for (int bits = 1; bits <= 32; ++bits) {
    const auto modulus = 1LL << bits;
    // Simulate events forward so the oracle never decodes a wrapped delta.
    const long long start = modulus - 1;
    long long events = 0;
    std::vector<std::uint32_t> samples{static_cast<std::uint32_t>(start)};
    for (int i = 0; i < 256; ++i) {
      events += static_cast<long long>(rng()) % modulus;
      samples.push_back(static_cast<std::uint32_t>((start + events) % modulus));
    }
    CheckTotal(samples, bits, events);
  }
}

TEST(CounterTotal, SpanAcceptsArrayAndSubrange) {
  constexpr std::array<std::uint32_t, 5> samples{10, 14, 1, 3, 5};
  EXPECT_EQ(CounterTotal::counter_total_span(samples, 4), 11u);
  EXPECT_EQ(CounterTotal::counter_total_span(std::span{samples}.subspan(1, 3), 4),
            5u);
}

TEST(CounterTotal, SpanRejectsInvalidBitWidths) {
  for (unsigned bits : {0u, 33u}) {
    EXPECT_THROW((void)CounterTotal::counter_total_span({}, bits),
                 std::invalid_argument);
  }
}
}  // namespace
