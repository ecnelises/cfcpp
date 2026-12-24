/* cf-test
purpose = "Preserve a value in an engaged optional"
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
  auto r = sync_wait(just(42) | stopped_as_optional);
  return *std::get<0>(*r);
}
