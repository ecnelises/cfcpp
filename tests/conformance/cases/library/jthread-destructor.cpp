/* cf-test
purpose = "Automatic destruction requests stop before joining the worker."
clauses = ["thread.jthread.cons", "thread.jthread.stop"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>
int main() {
  int n = 0;
  {
    std::jthread a([&](std::stop_token token) {
      while (!token.stop_requested())
        std::this_thread::yield();
      n = 42;
    });
    if (a.get_id() == std::this_thread::get_id() ||
        !a.get_stop_token().stop_possible())
      return 1;
  }
  return n;
}
