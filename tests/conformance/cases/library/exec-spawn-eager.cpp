/* cf-test
purpose = "Finish synchronous work before returning from spawn"
clauses = ["exec.spawn"]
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
  int x = 0;
  simple_counting_scope s;
  spawn(just(42) | then([&](int n) noexcept { x = n; }), s.get_token());
  if (x != 42)
    return 1;
  sync_wait(s.join());
  return x;
}
