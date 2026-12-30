/* cf-test
purpose = "Propagate an exception from moving a noncopyable argument."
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
  A(const A &) = delete;
  A(A &&) { throw 42; }
};
int main() {
  A a;
  int n = 0;
  try {
    std::thread t([&](A &&) { ++n; }, std::move(a));
    t.join();
  } catch (int i) {
    return !n ? i : 0;
  }
  return 1;
}
