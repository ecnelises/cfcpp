/* cf-test
purpose = "Waiting for every contributor to count down publishes its preceding non-atomic writes."
clauses = ["thread.latch.class"]
mode = "run"
result = 42
hosted = true
*/
#include <latch>
#include <thread>
int main() {
  int a = 0, b = 0, c = 0;
  std::latch l(4);
  std::thread first([&] {
    a = 10;
    l.count_down(2);
  });
  std::thread second([&] {
    b = 20;
    l.count_down();
  });
  if (l.try_wait())
    return 1;
  c = 12;
  l.arrive_and_wait();
  int n = a + b + c;
  first.join();
  second.join();
  return l.try_wait() ? n : 2;
}
