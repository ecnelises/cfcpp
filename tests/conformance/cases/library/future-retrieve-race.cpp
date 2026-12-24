/* cf-test
purpose = "Retrieve a future concurrently with setting its result."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
int main() {
  std::promise<int> p;
  std::thread w([&] { p.set_value(42); });
  auto f = p.get_future();
  w.join();
  return f.get();
}
