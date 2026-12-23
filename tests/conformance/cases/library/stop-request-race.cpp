/* cf-test
purpose = "Only one concurrent request succeeds and invokes the callback on the requesting thread."
clauses = ["stopsource.mem", "stopcallback.cons", "thread.thread.member"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <stop_token>
#include <thread>
int main() {
  std::stop_source s;
  std::atomic<int> n = 0, wins = 0;
  std::thread::id won, ran;
  std::stop_callback cb(s.get_token(), [&] {
    ran = std::this_thread::get_id();
    if (!s.request_stop())
      ++n;
  });
  auto run = [&] {
    if (s.request_stop()) {
      won = std::this_thread::get_id();
      ++wins;
    }
  };
  std::thread a(run), b(run);
  a.join();
  b.join();
  return won == ran && n == 1 && wins == 1 ? 42 : 1;
}
