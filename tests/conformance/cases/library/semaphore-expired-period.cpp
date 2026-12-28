/* cf-test
purpose = "Honor expired deadlines in very coarse and fine units without preventing an immediate permit acquisition."
clauses = ["thread.sema.cnt", "thread.req.timing"]
hosted = true
mode = "run"
result = 42
*/
#include <chrono>
#include <semaphore>
using namespace std::chrono;
struct Epoch {
  using duration = nanoseconds;
  using rep = duration::rep;
  using period = duration::period;
  using time_point = std::chrono::time_point<Epoch>;
  static constexpr bool is_steady = false;
  static time_point now() noexcept { return time_point(duration(1)); }
};
int main() {
  using Long = duration<long long, std::exa>;
  using Short =
      duration<unsigned long long, std::ratio<1, 9223372036854775783LL>>;
  std::binary_semaphore s(0);
  if (s.try_acquire_until(time_point<Epoch, Long>(Long::min())))
    return 1;
  const time_point<Epoch, Short> past{Short(9223372036ULL)};
  if (s.try_acquire_until(past))
    return 2;
  s.release();
  return s.try_acquire_until(past) ? 42 : 3;
}
