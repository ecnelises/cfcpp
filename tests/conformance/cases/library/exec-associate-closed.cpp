/* cf-test
purpose = "Complete with stopped if the association was refused"
clauses = ["exec.associate"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  s.close();
  auto r = sync_wait(associate(just(42), s.get_token()));
  return r ? 0 : 42;
}
