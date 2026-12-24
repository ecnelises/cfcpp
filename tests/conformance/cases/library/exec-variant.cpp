/* cf-test
purpose = "Deliver a single value through a variant"
clauses = ["exec.into.variant"]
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
  auto r = sync_wait(just(42) | into_variant);
  return std::get<0>(std::get<0>(std::get<0>(*r)));
}
