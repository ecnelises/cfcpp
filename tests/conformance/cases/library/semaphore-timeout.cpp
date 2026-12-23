/* cf-test
purpose = "A relative timeout expires without a permit and a later timed acquire can succeed."
clauses = ["thread.sema.cnt"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <semaphore>
#include <thread>
int main() {
  std::binary_semaphore gate{0};
  auto start = std::chrono::steady_clock::now();
  if (gate.try_acquire_for(std::chrono::microseconds(30)))
    return 1;
  if (std::chrono::steady_clock::now() - start < std::chrono::microseconds(30))
    return 2;
  std::thread t([&] { gate.release(); });
  bool ok = gate.try_acquire_for(std::chrono::seconds(2));
  t.join();
  return ok ? 42 : 3;
}
