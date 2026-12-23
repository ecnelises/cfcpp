/* cf-test
purpose = "Move a token-independent worker with its stop source and then join explicitly."
clauses = ["thread.jthread.cons", "thread.jthread.stop", "thread.jthread.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
int main() {
  int n = 0;
  std::jthread empty;
  if (empty.get_stop_token().stop_possible() || empty.joinable())
    return 1;
  std::jthread a([&](int k) { n = k; }, 42);
  auto source = a.get_stop_source();
  std::jthread b(std::move(a));
  if (a.get_stop_token().stop_possible() || source != b.get_stop_source())
    return 2;
  b.join();
  return n;
}
