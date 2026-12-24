/* cf-test
purpose = "Propagate an exception from an eagerly started operation"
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
  simple_counting_scope s;
  auto f =
      spawn_future(just() | then([]() -> int { throw 42; }), s.get_token());
  int n = 0;
  try {
    sync_wait(std::move(f));
  } catch (int e) {
    n = e;
  }
  sync_wait(s.join());
  return n;
}
