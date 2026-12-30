/* cf-test
purpose = "Release both an owner in the callable and one passed by value."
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
struct F {
  P own;
  int *out;
  void operator()(P p) && { *out = *own + *p; }
};
int main() {
  int d = 0, x = 0;
  std::thread t(F{P(new int(20), D{&d}), &x}, P(new int(20), D{&d}));
  t.join();
  return d == 2 ? x + d : 0;
}
