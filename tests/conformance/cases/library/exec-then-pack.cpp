/* cf-test
purpose = "Forward a pack of values to a continuation"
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
  auto r = sync_wait(just(40, 2) | then([](int n, int m) { return n + m; }));
  return std::get<0>(*r);
}
