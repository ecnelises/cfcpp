/* cf-test
purpose = "Release a partially constructed callable if materialization of a later argument throws."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct F {
  int *live;
  F(int *p) : live(p) { ++*live; }
  F(const F &o) : live(o.live) { ++*live; }
  ~F() { --*live; }
  void operator()(int) {}
};
struct A {
  A() {}
  A(const A &) { throw 42; }
  operator int() const { return 0; }
};
int main() {
  int count = 0;
  F f(&count);
  A a;
  try {
    std::thread t(f, a);
    t.join();
  } catch (int i) {
    return count == 1 ? i : 0;
  }
  return 1;
}
