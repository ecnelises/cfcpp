/* cf-test
purpose = "A notification during unlock cannot turn an already expired absolute deadline into a successful wait."
clauses = ["thread.condvarany.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
struct Lock {
  std::condition_variable_any &cv;
  bool held = true;
  void unlock() {
    held = false;
    cv.notify_one();
  }
  void lock() { held = true; }
};
int main() {
  std::condition_variable_any cv;
  Lock lock{cv};
  auto status = cv.wait_until(lock, std::chrono::steady_clock::now());
  return lock.held && status == std::cv_status::timeout ? 42 : 1;
}
