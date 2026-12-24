/* cf-test
purpose = "Reject duplicate retrieval and completion without changing the stored value."
clauses = ["futures.promise", "futures.unique.future", "futures.errors"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::promise<int> p;
  auto f = p.get_future();
  int checks = 0;
  try {
    p.get_future();
  } catch (std::future_error &e) {
    if (e.code() == std::future_errc::future_already_retrieved)
      ++checks;
  }
  p.set_value(40);
  try {
    p.set_exception(std::make_exception_ptr(12));
  } catch (std::future_error &e) {
    if (e.code() == std::future_errc::promise_already_satisfied)
      ++checks;
  }
  return f.get() + checks;
}
