/* cf-test
purpose = "Repeatedly observe a shared exception propagated from a worker."
clauses = ["futures.promise", "futures.shared.future"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <future>
#include <thread>
int main() {
  std::promise<void> p;
  auto s = p.get_future().share();
  std::thread worker([&] {
    try {
      throw 21;
    } catch (...) {
      p.set_exception(std::current_exception());
    }
  });
  int result = 0;
  for (int i = 0; i < 2; ++i)
    try {
      s.get();
    } catch (int n) {
      result += n;
    }
  worker.join();
  return s.valid() ? result : 1;
}
