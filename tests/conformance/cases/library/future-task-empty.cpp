/* cf-test
purpose = "Diagnose operations on a task with no state."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::packaged_task<void()> t;
  int n = 0;
  try {
    t();
  } catch (std::future_error &e) {
    if (e.code() == std::future_errc::no_state)
      ++n;
  }
  try {
    t.reset();
  } catch (std::future_error &e) {
    if (e.code() == std::future_errc::no_state)
      ++n;
  }
  try {
    t.get_future();
  } catch (std::future_error &e) {
    if (e.code() == std::future_errc::no_state)
      ++n;
  }
  return n == 3 && !t.valid() ? 42 : 0;
}
