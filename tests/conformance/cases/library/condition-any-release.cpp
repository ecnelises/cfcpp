/* cf-test
purpose = "Accept a notification during the atomic release and wait operation."
clauses = ["thread.condition.condvarany", "thread.condvarany.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
struct Lock {
  std::condition_variable_any *c;
  bool held = true;
  void unlock() {
    held = false;
    c->notify_one();
  }
  void lock() { held = true; }
};
int main() {
  std::condition_variable_any cv;
  Lock l{&cv};
  cv.wait(l);
  return l.held ? 42 : 0;
}
