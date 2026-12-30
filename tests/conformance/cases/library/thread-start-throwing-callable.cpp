/* cf-test
purpose = "A throwing callable copy reports its exception in the creating thread."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct F {
  int *copies;
  F(int *p) : copies(p) {}
  F(const F &x) : copies(x.copies) { throw 42; }
  void operator()() { ++*copies; }
};
int main() {
  int invocations = 0;
  F f(&invocations);
  try {
    std::thread t(f);
    t.join();
  } catch (int i) {
    return invocations ? 0 : i;
  }
  return 1;
}
