/* cf-test
purpose = "Transfer a scope association to an operation"
clauses = ["exec.associate"]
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
  simple_counting_scope s;
  auto r = sync_wait(associate(just(42), s.get_token()));
  auto j = sync_wait(s.join());
  return r && j ? std::get<0>(*r) : 0;
}
