/* cf-test
purpose = "Release the parameter of a task that is never started"
clauses = ["task.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
struct Watch {
  int *n;
  explicit Watch(int &value) : n(&value) { ++*n; }
  Watch(Watch &&o) : n(std::exchange(o.n, nullptr)) {}
  ~Watch() {
    if (n)
      --*n;
  }
};
task<int> f(Watch w) { co_return 42; }
int main() {
  int n = 0;
  {
    auto t = f(Watch(n));
    if (n != 1)
      return 1;
  }
  return !n ? 42 : 0;
}
