/* cf-test
purpose = "Transfer ownership through a move-only init-capture."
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
  std::thread t([p = std::move(a), &x] { x = *p; });
  t.join();
  return !a && d == 1 ? x + d : 0;
}
