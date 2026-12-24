/* cf-test
purpose = "Wrap multiple values in one tuple"
clauses = ["exec.stopped.opt"]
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
  auto r = sync_wait(just(40, 2) | stopped_as_optional);
  auto [a, b] = *std::get<0>(*r);
  return a + b;
}
