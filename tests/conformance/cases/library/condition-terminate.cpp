/* cf-test
purpose = "Invoke the terminate handler if acquiring the original lock fails."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait", "except.terminate"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <cstdlib>
#include <exception>
void finish() { std::_Exit(42); }
struct Gate {
  std::condition_variable_any *cv;
  void unlock() { cv->notify_one(); }
  void lock() { throw 1; }
};
int main() {
  std::set_terminate(finish);
  std::condition_variable_any cv;
  Gate l{&cv};
  try {
    cv.wait(l);
  } catch (...) {
    return 2;
  }
  return 1;
}
