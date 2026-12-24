/* cf-test
purpose = "Release coroutine parameters before publishing a value"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>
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
task<int> f(Watch w) { co_return *w.n; }
int main() {
  int n = 0;
  auto t = f(Watch(n));
  auto r = sync_wait(std::move(t) |
                     then([&](int i) { return i == 1 && n == 0 ? 42 : 0; }));
  return std::get<0>(*r);
}
