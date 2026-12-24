/* cf-test
purpose = "Resetting a task abandons any unsatisfied result."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::packaged_task<int()> t([] { return 42; });
  auto prior = t.get_future();
  t.reset();
  auto current = t.get_future();
  t();
  try {
    prior.get();
  } catch (std::future_error &e) {
    return e.code() == std::future_errc::broken_promise ? current.get() : 0;
  }
  return 1;
}
