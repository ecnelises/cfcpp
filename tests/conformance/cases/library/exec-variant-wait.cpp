/* cf-test
purpose = "Return a variant containing multiple result values"
clauses = ["exec.sync.wait.var"]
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
  auto r = std::this_thread::sync_wait_with_variant(just(40, 2));
  auto [a, b] = std::get<0>(*r);
  return a + b;
}
