/* cf-test
purpose = "Support the void default result"
clauses = ["task.promise", "task.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<> f() { co_return; }
int main() { return sync_wait(f()) ? 42 : 1; }
