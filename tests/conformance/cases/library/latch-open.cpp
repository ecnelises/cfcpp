/* cf-test
purpose = "A zero-count latch allows repeated waits and zero decrements."
clauses = ["thread.latch.class"]
mode = "run"
result = 42
hosted = true
*/
#include <latch>
int main() {
  std::latch empty(0);
  empty.count_down(0);
  empty.wait();
  empty.arrive_and_wait(0);
  return empty.try_wait() ? 42 : 1;
}
