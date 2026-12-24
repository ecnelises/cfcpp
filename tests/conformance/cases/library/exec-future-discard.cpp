/* cf-test
purpose = "Release completed work when discarding the future"
clauses = ["exec.spawn.future"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  {
    auto f = spawn_future(just(1), s.get_token());
  }
  return sync_wait(s.join()) ? 42 : 0;
}
