/* cf-test
purpose = "Destroying a callback on another thread waits for the running invocation."
clauses = ["stopcallback.cons", "thread.thread.member"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <stop_token>
#include <thread>
std::atomic<int> state(0);
int n;
struct Slow {
  void operator()() && {
    state = 1;
    while (state.load() != 2)
      std::this_thread::yield();
    for (int i = 0; i < 4; ++i)
      std::this_thread::yield();
    n = 42;
  }
};
int main() {
  std::stop_source s;
  auto *cb = new std::stop_callback<Slow>(s.get_token(), Slow{});
  std::thread a([&] { s.request_stop(); });
  while (state.load() == 0)
    std::this_thread::yield();
  state = 2;
  delete cb;
  int result = n;
  a.join();
  return result;
}
