/* cf-test
purpose = "A copying exception stays on the constructing thread and destroys the partial task."
clauses = ["thread.thread.constr", "except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <memory>
#include <thread>
int live = 0;
struct Fn {
  Fn() { ++live; }
  Fn(const Fn &a) { ++live; }
  ~Fn() { --live; }
  void operator()(int) && {}
};
struct Arg {
  operator int() { return 0; }
  Arg() = default;
  Arg(const Arg &) { throw 2; }
};
int main() {
  Fn f;
  Arg a;
  try {
    std::thread t(f, a);
    t.join();
  } catch (int n) {
    return n == 2 && live == 1 ? 42 : live;
  }
  return 0;
}
