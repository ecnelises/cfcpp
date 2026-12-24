/* cf-test
purpose = "Honor a stop request inside unlock and evaluate the predicate after relocking."
clauses = ["thread.condition.condvarany", "thread.condvarany.intwait"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
struct Gate {
  std::stop_source *source;
  bool held = true;
  void unlock() {
    held = false;
    source->request_stop();
  }
  void lock() { held = true; }
};
int main() {
  std::stop_source source;
  Gate lock{&source};
  std::condition_variable_any cv;
  int checks = 0;
  auto ok = cv.wait(lock, source.get_token(), [&] { return ++checks > 1; });
  return ok && lock.held && checks == 2 ? 42 : 1;
}
