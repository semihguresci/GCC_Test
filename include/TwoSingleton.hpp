/*
Implement the singleton pattern with a twist. First, instead of storing one
instance, store two instances. And in every even call of get_instance(), return
the first instance and in every odd call of get_instance(), return the second
instance.
*/

#ifndef TWO_SINGLETON_HPP
#define TWO_SINGLETON_HPP
#include <atomic>
#include <cstdint>

class TwoSingleton
{
public:
  TwoSingleton(const TwoSingleton&)            = delete;
  TwoSingleton& operator=(const TwoSingleton&) = delete;
  TwoSingleton(TwoSingleton&&)                 = delete;
  TwoSingleton& operator=(TwoSingleton&&)      = delete;
  ~TwoSingleton()                              = default;

  static TwoSingleton& get_instance()
  {
    static TwoSingleton first(1);
    static TwoSingleton second(2);
    static std::atomic<std::uint64_t> calls{0};
    const auto count = calls.fetch_add(1, std::memory_order_relaxed);
    return (count % 2 == 0) ? first : second;
  }

  int id() const
  {
    return id_;
  }

private:
  explicit TwoSingleton(int id)
      : id_(id)
  {}
  int id_;
};

#endif // !TWO_SINGLETON_HPP
