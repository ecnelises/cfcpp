/* cf-test
purpose = "Start a void sender in a simple scope"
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
  spawn(just(), s.get_token());
  return sync_wait(s.join()) ? 42 : 0;
}
