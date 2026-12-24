/* cf-test
purpose = "Cancel a long relative wait in the middle of releasing a user lock."
clauses = ["thread.condition.condvarany", "thread.condvarany.intwait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
#include <thread>
struct Gate {
  std::condition_variable_any *cv;
  std::stop_source *request;
  int acquired = 0;
  void unlock() { request->request_stop(); }
  void lock() { ++acquired; }
};
int main() {
  std::condition_variable_any cv;
  std::stop_source request;
  Gate gate{&cv, &request};
  bool ready = cv.wait_for(gate, request.get_token(), std::chrono::hours(1),
                           [] { return false; });
  return !ready && gate.acquired == 1 ? 42 : 0;
}
