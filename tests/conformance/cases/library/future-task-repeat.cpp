/* cf-test
purpose = "Discard a non-void return and reject repeated execution."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  int n = 0;
  std::packaged_task<void()> t([&]() {
    ++n;
    return -1;
  });
  auto f = t.get_future();
  t();
  f.get();
  try {
    t();
  } catch (std::future_error &e) {
    return n == 1 && e.code() == std::future_errc::promise_already_satisfied
               ? 42
               : 1;
  }
  return 2;
}
