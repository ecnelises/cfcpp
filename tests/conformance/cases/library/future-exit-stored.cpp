/* cf-test
purpose = "Reject a second setting while publication waits for thread exit."
clauses = ["futures.promise", "futures.unique.future"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <future>
#include <thread>
struct Death {
  int *v;
  ~Death() { *v += 2; }
};
void work(std::promise<int> p, int *v) {
  static thread_local Death d{v};
  (void)d;
  p.set_value_at_thread_exit(40);
  try {
    p.set_value(1);
  } catch (std::future_error &e) {
    if (e.code() != std::future_errc::promise_already_satisfied)
      *v = 1;
  }
}
int main() {
  int n = 0;
  std::promise<int> p;
  auto f = p.get_future();
  std::thread t(work, std::move(p), &n);
  int x = f.get();
  int y = n;
  t.join();
  return x + y;
}
