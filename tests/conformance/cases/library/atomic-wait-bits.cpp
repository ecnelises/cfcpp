/* cf-test
purpose = "Floating waits distinguish signed zeros and compare equal NaN representations bit for bit."
clauses = ["atomics.wait", "atomics.types.float"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <bit>
#include <thread>
int main() {
  auto nan = std::bit_cast<double>(0x7ff8000000000012ULL);
  std::atomic<double> value(nan);
  std::atomic_flag ready;
  std::thread t([&] {
    ready.test_and_set();
    std::atomic_flag_notify_one(&ready);
    value.wait(nan);
    value.wait(0.0);
  });
  std::atomic_flag_wait(&ready, false);
  value.store(-0.0);
  value.notify_all();
  t.join();
  return std::bit_cast<unsigned long long>(value.load()) ==
                 0x8000000000000000ULL
             ? 42
             : 1;
}
