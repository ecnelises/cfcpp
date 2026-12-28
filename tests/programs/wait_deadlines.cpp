#include <__cf/timeout>
#include <cstdint>
#include <limits>

using namespace std::chrono;

// Observe the computed interval directly. A scheduler can wake early or
// deliver a timeout late, hiding arithmetic errors in sub-nanosecond cases.
template<class Duration> struct TestClock {
  using duration = Duration;
  using time_point = std::chrono::time_point<TestClock>;
  static inline Duration current{};
  static time_point now() { return time_point(current); }
};
template<class A, class B> long long until(A end, B now) {
  using Clock = TestClock<B>;
  Clock::current = now;
  return std::__cf::remaining(time_point<Clock, A>(end));
}

int main() {
  using Half = duration<long long, std::ratio<1, 2000000000>>;
  using Third = duration<long long, std::ratio<1, 3000000000>>;
  if (until(Half(1), Third(1)) != 1 || until(Third(1), Half(1)) != 0)
    return 1;
  if (until(Half(1), Third(-1)) != 1 || until(Half(1), Third(-2)) != 2 ||
      until(Half(-1), Third(-2)) != 1 || until(Half(-2), Third(-3)) != 0)
    return 2;
  if (until(seconds(1), Half(1999999999)) != 1)
    return 3;
  // Both absolute seconds counts exceed 64 bits. They differ by one.
  constexpr long long a = 10000000003LL, b = a + 1, k = 913733110;
  using A = duration<long long, std::ratio<a>>;
  using B = duration<long long, std::ratio<b>>;
  A later(b * k - 1);
  B earlier(a * k - 1);
  if (until(later, earlier) != 1000000000 || until(earlier, later) != 0)
    return 4;
  using Fine = duration<long long, std::atto>;
  using Unsigned = duration<unsigned long long, std::atto>;
  if (until(Unsigned::max(), Fine::min()) != 27670116111LL)
    return 5;
  constexpr auto limit = std::numeric_limits<long long>::max();
  if (until(seconds(9223372037LL), nanoseconds(145224194)) != limit - 1 ||
      until(seconds(9223372037LL), nanoseconds(145224192)) != limit)
    return 6;
  if (until(nanoseconds::max(), nanoseconds::min()) != limit ||
      until(nanoseconds::min(), nanoseconds::max()) != 0)
    return 7;
  if (std::__cf::timeout_ns(
          duration<double>(std::numeric_limits<double>::infinity())) != limit ||
      std::__cf::timeout_ns(duration<double, std::atto>(0.5)) != 1)
    return 8;
  return 0;
}
