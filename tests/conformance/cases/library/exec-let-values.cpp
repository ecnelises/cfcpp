/* cf-test
purpose = "Save each argument of a multi-value completion"
clauses = ["exec.let"]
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
  auto s = just(19, 23) | let_value([](int &a, int &b) { return just(a + b); });
  return std::get<0>(*sync_wait(s));
}
