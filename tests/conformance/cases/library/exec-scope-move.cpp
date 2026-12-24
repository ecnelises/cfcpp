/* cf-test
purpose = "Move an association and prevent further acquisition after close"
clauses = ["exec.scope.counting", "exec.scope.concepts"]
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
  {
    auto a = t.try_associate();
    auto b = std::move(a);
    if (a || !b || a.try_associate())
      return 1;
    s.close();
    if (b.try_associate())
      return 0;
  }
  return sync_wait(s.join()) ? 42 : 0;
}
