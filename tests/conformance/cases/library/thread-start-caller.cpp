/* cf-test
purpose = "Materialize the argument in the creating thread and read it from a different thread."
clauses = ["thread.thread.constr", "thread.thread.this"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct A {
  std::thread::id creator;
  A() = default;
  A(const A &) : creator(std::this_thread::get_id()) {}
};
int main() {
  A a;
  auto caller = std::this_thread::get_id();
  int r = 0;
  std::thread t(
      [&](const A &ref) {
        if (ref.creator == caller && caller != std::this_thread::get_id())
          r = 42;
      },
      a);
  t.join();
  return r;
}
