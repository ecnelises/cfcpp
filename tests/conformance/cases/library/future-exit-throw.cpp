/* cf-test
purpose = "Publish an exception at thread exit after destroying a moved provider."
clauses = ["futures.promise", "futures.unique.future", "basic.stc.thread"]
mode = "run"
result = 42
hosted = true
*/
#include <exception>
#include <future>
#include <thread>
void work(std::promise<int> p) {
  p.set_exception_at_thread_exit(std::make_exception_ptr(42));
}
int main() {
  std::promise<int> p;
  auto f = p.get_future();
  std::thread worker(work, std::move(p));
  int n = 0;
  try {
    f.get();
  } catch (int v) {
    n = v;
  }
  worker.join();
  return n;
}
