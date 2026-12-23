/* cf-test
purpose = "Round up a fractional delay and recheck the steady clock after absolute sleeps."
clauses = ["thread.thread.this", "thread.thread.static"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <chrono>
int main() {
  using namespace std::chrono;
  auto hint = std::thread::hardware_concurrency();
  (void)hint;
  std::this_thread::sleep_for(seconds(-1));
  auto before = steady_clock::now();
  std::this_thread::sleep_for(duration<double, std::micro>(25.5));
  auto after = steady_clock::now();
  if (after - before < microseconds(25))
    return 1;
  auto stop = after + microseconds(30);
  std::this_thread::sleep_until(stop);
  return steady_clock::now() >= stop ? 42 : 2;
}
