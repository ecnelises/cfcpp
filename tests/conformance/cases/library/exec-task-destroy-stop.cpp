/* cf-test
purpose = "Release coroutine parameters before publishing a stop"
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
task<int> f(Watch w) {
  co_await just_stopped();
  co_return 1;
}
int main() {
  int n = 0;
  auto t = f(Watch(n));
  auto r =
      sync_wait(std::move(t) | upon_stopped([&] { return n == 0 ? 42 : 0; }));
  return std::get<0>(*r);
}
