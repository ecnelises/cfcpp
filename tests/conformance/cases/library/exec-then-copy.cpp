/* cf-test
purpose = "Copy a continuation when connecting an lvalue"
clauses = ["exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = then(just(40), [](int n) noexcept { return n + 2; });
  auto r = sync_wait(s);
  return std::get<0>(*r);
}
