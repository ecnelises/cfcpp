/* cf-test
purpose = "An arrival token can wait after completion of its phase and a later phase can use fewer participants."
clauses = ["thread.barrier.class"]
mode = "run"
result = 42
hosted = true
*/
#include <barrier>
int main() {
  std::barrier b(2);
  auto token = b.arrive();
  b.arrive_and_drop();
  b.wait(std::move(token));
  b.arrive_and_wait();
  return 42;
}
