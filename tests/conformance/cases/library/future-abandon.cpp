/* cf-test
purpose = "Abandoning an unfulfilled promise stores the broken promise exception."
clauses = ["futures.promise", "futures.unique.future", "futures.state"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
int main() {
  std::future<int> f;
  {
    std::promise<int> p;
    f = p.get_future();
  }
  try {
    return f.get();
  } catch (const std::future_error &e) {
    return !f.valid() && e.code() == std::future_errc::broken_promise ? 42 : 0;
  }
}
