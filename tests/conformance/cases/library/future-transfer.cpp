/* cf-test
purpose = "Move a provider to another thread and diagnose its original empty state."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <thread>
void send(std::promise<int> out) { out.set_value(42); }
int main() {
  std::promise<int> p;
  auto f = p.get_future();
  std::thread t(send, std::move(p));
  int n = f.get();
  t.join();
  try {
    p.set_value(1);
  } catch (std::future_error &e) {
    return e.code() == std::future_errc::no_state ? n : 0;
  }
  return 1;
}
