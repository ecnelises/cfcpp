/* cf-test
purpose = "Opposite lock orders on the same three mutexes permit both participants to progress."
clauses = ["thread.lock.scoped", "thread.lock.algorithm"]
mode = "run"
result = 42
hosted = true
*/
#include <latch>
#include <mutex>
#include <shared_mutex>
#include <thread>
int main() {
  std::mutex a, b, c;
  std::latch start(2);
  int n = 0;
  auto first = [&] {
    start.arrive_and_wait();
    for (int i = 0; i < 7; ++i) {
      std::scoped_lock g(a, b, c);
      n += 2;
    }
  };
  auto second = [&] {
    start.arrive_and_wait();
    for (int i = 0; i < 7; ++i) {
      std::scoped_lock g(c, b, a);
      n += 4;
    }
  };
  std::thread t(first);
  second();
  t.join();
  return n;
}
