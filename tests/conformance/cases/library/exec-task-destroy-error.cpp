/* cf-test
purpose = "Destroy the frame before converting the yielded error"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Watch {
  int *n;
  explicit Watch(int &value) : n(&value) { ++*n; }
  Watch(Watch &&o) : n(std::exchange(o.n, nullptr)) {}
  ~Watch() {
    if (n)
      --*n;
  }
};
struct E {
  using error_types = completion_signatures<set_error_t(int)>;
};
struct Err {
  int *n;
  operator int() && { return *n == 0 ? 42 : 1; }
};
task<int, E> f(Watch w) {
  co_yield with_error{Err{w.n}};
  co_return 2;
}
int main() {
  int n = 0;
  try {
    sync_wait(f(Watch(n)));
  } catch (int i) {
    return i;
  }
  return 3;
}
