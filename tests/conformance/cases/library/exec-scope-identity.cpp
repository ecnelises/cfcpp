/* cf-test
purpose = "Preserve the identity of a sender wrapped by a simple scope"
clauses = ["exec.simple.counting.token"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  simple_counting_scope s;
  auto t = s.get_token();
  auto j = just(42);
  return &t.wrap(j) == &j ? 42 : 0;
}
