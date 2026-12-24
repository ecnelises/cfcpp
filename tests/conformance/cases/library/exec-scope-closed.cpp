/* cf-test
purpose = "Close an unused scope without opening it"
clauses = ["exec.simple.counting.mem"]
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
  s.close();
  if (t.try_associate())
    return 0;
  return 42;
}
