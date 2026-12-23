/* cf-test
purpose = "Successive phases run their completion once and permanently remove a departing participant."
clauses = ["thread.barrier.class"]
mode = "run"
result = 42
hosted = true
*/
#include <barrier>
#include <thread>
int main() {
  int n = 0;
  std::barrier b(2, [&]() noexcept { n += 14; });
  std::thread a([&] {
    b.arrive_and_wait();
    b.arrive_and_drop();
  });
  b.arrive_and_wait();
  auto t = b.arrive();
  b.wait(std::move(t));
  b.arrive_and_wait();
  a.join();
  return n;
}
