/* cf-test
purpose = "Complete with an empty tuple for two void children"
clauses = ["exec.when.all"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() { return sync_wait(when_all(just(), just())) ? 42 : 1; }
