#include "gtest_common.hpp"
#include "url_shortener.hpp"

using namespace url;

TEST(URLShortener, ShortenAndRetrieve)
{
  URLShortener url_shortener;
  std::string long_url  = "https://www.example.com/some/very/long/url";
  std::string short_url = url_shortener.shorten(long_url);
  EXPECT_FALSE(short_url.empty());
  auto retrieved_url = url_shortener.restore(short_url);
  ASSERT_TRUE(retrieved_url.has_value());
  EXPECT_EQ(retrieved_url.value(), long_url);
}
