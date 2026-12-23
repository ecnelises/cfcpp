/* cf-test
purpose = "Try to take available permits even when the supplied deadline has already passed."
clauses = ["thread.sema.cnt"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <semaphore>
int main() {
  using namespace std::chrono;
  std::counting_semaphore<4> s(2);
  auto past = steady_clock::now() - seconds(10);
  if (!s.try_acquire_until(past) || !s.try_acquire_for(seconds(-1)))
    return 1;
  if (s.try_acquire_until(past) || s.try_acquire_for(nanoseconds::zero()))
    return 2;
  s.release(0);
  if (s.try_acquire())
    return 3;
  s.release(4);
  for (int i = 0; i < 4; ++i)
    s.acquire();
  return s.try_acquire() ? 4 : 42;
}
