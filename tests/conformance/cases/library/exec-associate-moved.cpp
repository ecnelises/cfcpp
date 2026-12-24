/* cf-test
purpose = "Consume an association once"
clauses = ["exec.associate"]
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
  simple_counting_scope scope;
  {
    auto s = associate(just(), scope.get_token());
    auto r = sync_wait(std::move(s));
    auto r2 = sync_wait(std::move(s));
    if (!r || r2)
      return 1;
  }
  return sync_wait(scope.join()) ? 42 : 0;
}
