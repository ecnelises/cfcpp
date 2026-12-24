/* cf-test
purpose = "Release the association after a stopped completion"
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
  simple_counting_scope s;
  spawn(just_stopped(), s.get_token());
  return sync_wait(s.join()) ? 42 : 0;
}
