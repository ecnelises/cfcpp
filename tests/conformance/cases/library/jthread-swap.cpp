/* cf-test
purpose = "Swap the stop sources along with the handles and verify callback execution after joining."
clauses = ["thread.jthread.special", "thread.jthread.mem", "thread.jthread.static", "thread.jthread.stop"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
int main() {
  std::jthread a([] {}), b;
  auto t = a.get_stop_token();
  auto h = a.native_handle();
  auto id = a.get_id();
  swap(a, b);
  if (a.joinable() || t != b.get_stop_token() || id != b.get_id() ||
      b.native_handle() != h)
    return 1;
  b.join();
  int n = 0;
  std::stop_callback cb(t, [&] { n = 42; });
  auto source = b.get_stop_source();
  if (!source.request_stop() || b.request_stop())
    return 2;
  (void)std::jthread::hardware_concurrency();
  return n;
}
