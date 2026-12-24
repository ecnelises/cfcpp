/* cf-test
purpose = "Release and abandon the previous state during provider move assignment."
clauses = ["futures.promise", "futures.unique.future", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::promise<int> a, b;
  auto fa = a.get_future(), fb = b.get_future();
  a = std::move(b);
  a.set_value(42);
  try {
    fa.get();
  } catch (const std::future_error &e) {
    return e.code() == std::future_errc::broken_promise ? fb.get() : 1;
  }
  return 2;
}
