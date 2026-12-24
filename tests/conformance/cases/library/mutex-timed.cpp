/* cf-test
purpose = "An expired timeout still permits an immediate lock when the mutex is free."
clauses = ["thread.timedmutex.class", "thread.lock.unique.cons", "thread.lock.unique.locking"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <mutex>
int main() {
  using namespace std::chrono;
  std::timed_mutex m;
  std::unique_lock x(m, steady_clock::now() - seconds(1));
  if (!x)
    return 1;
  x.unlock();
  if (!x.try_lock_for(microseconds(-1)))
    return 2;
  x.unlock();
  return x.try_lock_until(steady_clock::now() + milliseconds(1)) ? 42 : 3;
}
