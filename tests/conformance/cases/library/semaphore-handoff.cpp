/* cf-test
purpose = "Acquire a released permit after two participants meet at a latch."
clauses = ["thread.sema.cnt", "thread.latch.class"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <latch>
#include <semaphore>
#include <thread>
int main() {
  std::counting_semaphore<3> s(0);
  std::latch l(2);
  if (s.try_acquire_for(std::chrono::microseconds(12)))
    return 1;
  int x = 0;
  std::thread a([&] {
    l.arrive_and_wait();
    s.acquire();
    x = 42;
  });
  l.arrive_and_wait();
  s.release();
  a.join();
  return x;
}
