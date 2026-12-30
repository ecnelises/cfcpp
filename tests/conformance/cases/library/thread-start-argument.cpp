/* cf-test
purpose = "Move an owning argument with a stateful deleter into the invocation."
clauses = ["thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
#include <utility>
struct D {
  int *count;
  void operator()(int *p) const {
    ++*count;
    delete p;
  }
};
using P = std::unique_ptr<int, D>;
int main() {
  int d = 0, x = 0;
  P a(new int(41), D{&d});
  std::thread t([&x](P p) { x = *p; }, std::move(a));
  t.join();
  return d == 1 && !a ? x + d : 0;
}
