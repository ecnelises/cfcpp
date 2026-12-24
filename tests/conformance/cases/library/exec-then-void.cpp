/* cf-test
purpose = "Defer a void continuation until start"
clauses = ["exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  int n = 0;
  auto s = just(40) | then([&](int v) { n = v + 2; });
  if (n != 0)
    return 1;
  auto r = sync_wait(std::move(s));
  return r ? n : 0;
}
