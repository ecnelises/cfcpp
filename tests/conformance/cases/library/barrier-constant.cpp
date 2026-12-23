/* cf-test
purpose = "Default-completion barriers, latches and semaphores accept constant initialization."
clauses = ["thread.barrier.class", "thread.latch.class", "thread.sema.cnt"]
mode = "run"
result = 42
hosted = true
*/
#include <barrier>
#include <latch>
#include <semaphore>
constinit std::barrier<> b(1);
constinit std::latch l(1);
constinit std::binary_semaphore s(1);
int main() {
  b.arrive_and_wait();
  l.count_down();
  return s.try_acquire() && l.try_wait() ? 42 : 0;
}
