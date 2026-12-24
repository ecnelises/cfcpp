/* cf-test
purpose = "Invoke an unchunked function with unsigned indices"
clauses = ["exec.bulk"]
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
  auto s =
      just(21) | bulk_unchunked(par, 7u, [](unsigned i, int &n) { n += i; });
  return std::get<0>(*sync_wait(std::move(s)));
}
