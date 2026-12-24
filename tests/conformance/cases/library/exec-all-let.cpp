/* cf-test
purpose = "End a join operation before starting the saved continuation"
clauses = ["exec.when.all", "exec.let"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto s = when_all(just(40), just(2)) |
           let_value([](int &a, int &b) { return just(a + b); });
  return std::get<0>(*std::this_thread::sync_wait(s));
}
