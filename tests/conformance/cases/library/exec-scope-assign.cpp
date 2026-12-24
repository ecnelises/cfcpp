/* cf-test
purpose = "Release a previous association on move assignment"
clauses = ["exec.scope.concepts"]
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
  counting_scope s;
  auto t = s.get_token();
  auto a = t.try_associate();
  auto r = std::move(a);
  auto b = t.try_associate();
  b = std::move(r);
  b = {};
  return sync_wait(s.join()) ? 42 : 0;
}
