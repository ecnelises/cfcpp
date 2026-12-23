/* cf-test
purpose = "Move assignment stops and joins the old worker and transfers the new stop state."
clauses = ["thread.jthread.cons", "thread.jthread.stop", "thread.jthread.mem"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
#include <utility>
int main() {
  int n = 0;
  std::jthread a([&](std::stop_token t) {
    while (!t.stop_requested())
      std::this_thread::yield();
    n = 20;
  });
  std::jthread b([] {});
  auto first = a.get_stop_token(), second = b.get_stop_token();
  auto id = b.get_id();
  a = std::move(a);
  if (first.stop_requested())
    return 1;
  a = std::move(b);
  if (n != 20 || !first.stop_requested() || a.get_id() != id ||
      a.get_stop_token() != second || b.joinable() ||
      b.get_stop_token().stop_possible())
    return 2;
  a.join();
  if (!a.request_stop() || !second.stop_requested())
    return 3;
  return n + 22;
}
