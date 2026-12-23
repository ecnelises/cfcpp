/* cf-test
purpose = "Check duration algorithms with integral, floating and unrelated destination types."
clauses = ["time.duration.alg", "time.duration.cast", "time.traits.is.clock"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
template <class To, class From>
concept Castable = requires(From x) {
  duration_cast<To>(x);
  floor<To>(x);
  ceil<To>(x);
};
template <class To, class From>
concept Roundable = requires(From x) { round<To>(x); };
template <class D>
concept Signed = requires(D d) { std::chrono::abs(d); };
static_assert(Castable<seconds, minutes> &&
              Castable<duration<double>, seconds>);
static_assert(!Castable<bool, seconds>);
static_assert(!Roundable<duration<float>, seconds> &&
              Roundable<seconds, duration<float>>);
static_assert(!Signed<duration<unsigned>> && Signed<seconds>);
static_assert(!is_clock_v<seconds>);
int main() { return 42; }
