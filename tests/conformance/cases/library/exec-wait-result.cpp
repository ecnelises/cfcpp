/* cf-test
purpose = "Return a tuple in an engaged optional"
clauses = ["exec.sync.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>
#include <optional>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto r = sync_wait(just(42));
  static_assert(std::same_as<decltype(r), std::optional<std::tuple<int>>>);
  return std::get<0>(*r);
}
