/* cf-test
purpose = "Wait and deliver an exit notification from different translation units."
clauses = ["thread.condition.nonmember", "basic.stc.thread", "dcl.inline"]
mode = "run"
result = 42
hosted = true
units = ["units/condition.cc"]
*/
#include <condition_variable>
#include <thread>
void later(std::condition_variable &, std::mutex &, int &);
int main() {
  std::mutex m;
  std::condition_variable cv;
  int n = 0;
  std::unique_lock hold(m);
  std::thread worker([&] { later(cv, m, n); });
  cv.wait(hold, [&] { return n != 0; });
  int value = n;
  worker.join();
  return value;
}
