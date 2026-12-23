/* cf-test
purpose = "Move construction transfers the only joinable handle to a captured invocation."
clauses = ["thread.thread.constr", "thread.thread.member", "thread.thread.id"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
int main() {
  int out = 0;
  std::thread a([&] { out = 42; });
  if (!a.joinable() || a.get_id() == std::this_thread::get_id())
    return 1;
  std::thread b(std::move(a));
  if (a.joinable())
    return 2;
  b.join();
  return out;
}
