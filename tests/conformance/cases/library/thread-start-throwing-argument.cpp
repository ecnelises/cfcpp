/* cf-test
purpose = "A throwing argument copy prevents invocation."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct A {
  A() {}
  A(const A &) { throw 42; }
};
int main() {
  int n = 0;
  A a;
  try {
    std::thread t([&n](A) { n = 1; }, a);
    t.join();
  } catch (int i) {
    return n ? 0 : i;
  }
  return 1;
}
