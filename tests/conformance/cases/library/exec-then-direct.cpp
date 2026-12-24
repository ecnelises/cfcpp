/* cf-test
purpose = "Transform a value by direct function application"
clauses = ["exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = then(just(40), [](int n) noexcept { return n + 2; });
  auto r = sync_wait(std::move(s));
  return std::get<0>(*r);
}
