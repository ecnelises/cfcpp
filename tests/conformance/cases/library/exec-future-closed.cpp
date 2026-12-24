/* cf-test
purpose = "Complete with stopped when a scope cannot accept the future"
clauses = ["exec.spawn.future"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  counting_scope s;
  s.close();
  auto f = spawn_future(just(42), s.get_token());
  return sync_wait(std::move(f)) ? 0 : 42;
}
